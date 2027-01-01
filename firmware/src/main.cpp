#include <Arduino.h>
#include <HX711.h>
#include <Preferences.h>
#include <BLEDevice.h>
#include <BLE2902.h>
#include <freertos/queue.h>
#include <atomic>
#include "reminder.h"

constexpr int HX_DOUT = 4, HX_SCK = 3, BUZZER = 1;
constexpr unsigned MAX_MINUTES = UINT32_MAX / 60000UL;
constexpr char SERVICE[] = "6e400001-b5a3-f393-e0a9-e50e24dcca9e";
constexpr char RX_UUID[] = "6e400002-b5a3-f393-e0a9-e50e24dcca9e";
constexpr char TX_UUID[] = "6e400003-b5a3-f393-e0a9-e50e24dcca9e";

HX711 scale;
Preferences settings;
Reminder reminder;
BLEServer *server;
BLECharacteristic *status;
struct Command { char text[32]; };
QueueHandle_t commands;
std::atomic<bool> advertiseAgain{false};

long samples[10], zeroRaw = 0, cupRaw = 0, zeroNoise = 0;
unsigned sampleCount = 0, nextSample = 0, minutes = 0;
bool calibrated = false, haveZero = false;
Cup cup = Cup::Unknown, candidate = Cup::Unknown;
uint32_t lastReading = 0, candidateSince = 0;

void reply(const char *text) {
    Serial.println(text);
    status->setValue(text);
    if (server->getConnectedCount()) status->notify();
}

void reportStatus() {
    if (!calibrated) { reply(haveZero ? "setup cup" : "setup zero"); return; }
    if (!minutes) { reply("setup interval"); return; }
    if (cup == Cup::Unknown || uint32_t(millis() - lastReading) > 1000) {
        reply("sensor not ready");
        return;
    }
    const char *phases[] = {"wait", "drink", "pause", "refill"};
    const char *cups[] = {"off", "empty", "water", "?"};
    char text[21];
    snprintf(text, sizeof(text), "%s %s %u", phases[int(reminder.phase)], cups[int(cup)], minutes);
    reply(text);
}

long average() {
    int64_t sum = 0;
    for (long value : samples) sum += value;
    return long(sum / 10);
}

long spread() {
    long low = samples[0], high = samples[0];
    for (long value : samples) { low = min(low, value); high = max(high, value); }
    return high - low;
}

void handleCommand(const char *text) {
    String command(text);
    command.trim();
    if (command == "status") { reportStatus(); return; }

    if (command == "zero" || command == "cup") {
        if (calibrated) { reply("already calibrated"); return; }
        if (sampleCount < 10 || uint32_t(millis() - lastReading) > 1000) {
            reply("sensor not ready"); return;
        }
        if (command == "zero") {
            if (spread() > 1000) { reply("error: hold still"); return; }
            zeroRaw = average();
            zeroNoise = spread();
            haveZero = true;
            reply("ok zero");
        } else {
            if (!haveZero) { reply("error: zero first"); return; }
            long reading = average(), difference = labs(reading - zeroRaw);
            if (difference <= max(100L, zeroNoise * 20)) { reply("error: place cup"); return; }
            if (spread() > difference / 10) { reply("error: hold still"); return; }
            cupRaw = reading;
            if (!settings.putLong("zero", zeroRaw) || !settings.putLong("cup", cupRaw) ||
                !settings.putBool("calibrated", true)) {
                reply("error: save failed"); return;
            }
            calibrated = true;
            reply("ok cup");
        }
    } else if (command.startsWith("interval ")) {
        if (!calibrated) { reply("calibrate first"); return; }
        const char *number = command.c_str() + 9;
        char *end;
        unsigned long value = strtoul(number, &end, 10);
        if (!isdigit(static_cast<unsigned char>(*number)) || *end || !value || value > MAX_MINUTES) {
            reply("error: interval"); return;
        }
        if (!settings.putUInt("minutes", value)) { reply("error: save failed"); return; }
        minutes = value;
        reminder.setInterval(minutes * 60000UL, millis());
        reply("ok interval");
    } else reply("unknown command");
}

class Writes : public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *characteristic) override {
        std::string value = characteristic->getValue();
        if (value.empty() || value.size() >= sizeof(Command::text)) return;
        Command command{};
        memcpy(command.text, value.data(), value.size());
        xQueueSend(commands, &command, 0);
    }
};

class Connections : public BLEServerCallbacks {
    void onDisconnect(BLEServer *) override { advertiseAgain = true; }
};

void setup() {
    digitalWrite(BUZZER, LOW);
    pinMode(BUZZER, OUTPUT);
    Serial.begin(115200);
    scale.begin(HX_DOUT, HX_SCK);
    pinMode(HX_DOUT, INPUT_PULLUP);
    settings.begin("hydrolarm", false);
    zeroRaw = settings.getLong("zero", 0);
    cupRaw = settings.getLong("cup", 0);
    calibrated = settings.getBool("calibrated", false) && labs(cupRaw - zeroRaw) > 100;
    minutes = settings.getUInt("minutes", 0);
    if (minutes > MAX_MINUTES) minutes = 0;
    reminder.setInterval(minutes * 60000UL, millis());

    commands = xQueueCreate(4, sizeof(Command));
    configASSERT(commands);
    BLEDevice::init("HydroLarm");
    server = BLEDevice::createServer();
    server->setCallbacks(new Connections());
    BLEService *service = server->createService(SERVICE);
    status = service->createCharacteristic(TX_UUID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
    status->addDescriptor(new BLE2902());
    service->createCharacteristic(RX_UUID, BLECharacteristic::PROPERTY_WRITE)->setCallbacks(new Writes());
    service->start();
    server->getAdvertising()->addServiceUUID(SERVICE);
    server->getAdvertising()->start();
    reportStatus();
}

void loop() {
    uint32_t now = millis();
    if (uint32_t(now - lastReading) > 1000) {
        sampleCount = 0;
        cup = candidate = Cup::Unknown;
    }
    if (scale.is_ready()) {
        long reading = scale.read();
        if (reading != 8388607 && reading != -8388608) {
            lastReading = now;
            samples[nextSample] = reading;
            nextSample = (nextSample + 1) % 10;
            if (sampleCount < 10) ++sampleCount;
            if (calibrated && sampleCount == 10) {
                long a = samples[(nextSample + 9) % 10];
                long b = samples[(nextSample + 8) % 10];
                long c = samples[(nextSample + 7) % 10];
                long middle = a + b + c - min(a, min(b, c)) - max(a, max(b, c));
                Cup readingCup = classifyCup(float(middle - zeroRaw) / float(cupRaw - zeroRaw));
                if (readingCup != candidate) { candidate = readingCup; candidateSince = now; }
                else if (uint32_t(now - candidateSince) >= 300) cup = candidate;
            }
        }
    }

    Command command;
    if (xQueueReceive(commands, &command, 0) == pdTRUE) handleCommand(command.text);
    static char serialLine[32];
    static unsigned length = 0;
    static bool tooLong = false;
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\r') continue;
        if (c == '\n') {
            serialLine[length] = '\0';
            if (!tooLong && length) handleCommand(serialLine);
            length = 0; tooLong = false;
        } else if (length < sizeof(serialLine) - 1) serialLine[length++] = c;
        else tooLong = true;
    }

    now = millis();
    bool fresh = sampleCount == 10 && uint32_t(now - lastReading) <= 1000;
    if (calibrated && minutes && fresh) reminder.update(cup, now);
    digitalWrite(BUZZER, calibrated && minutes && fresh && reminder.beep(cup) && now % 1000 < 200);
    if (advertiseAgain.exchange(false)) BLEDevice::startAdvertising();
    static uint32_t lastStatus = 0;
    if (uint32_t(now - lastStatus) >= 1000) { reportStatus(); lastStatus = now; }
    delay(5);
}
