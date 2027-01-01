#pragma once
#include <stdint.h>

enum class Cup { Absent, Empty, Water, Unknown };
enum class Phase { Waiting, Drinking, RefillDelay, Refilling };

inline Cup classifyCup(float weight) {
    // Weight is relative to the empty cup: no cup = 0, empty cup = 1.
    if (weight >= -0.10f && weight <= 0.10f) return Cup::Absent;
    if (weight >= 0.90f && weight <= 1.10f) return Cup::Empty;
    if (weight > 1.10f) return Cup::Water;
    return Cup::Unknown;
}

struct Reminder {
    Phase phase = Phase::Waiting;
    uint32_t interval = 0;
    uint32_t since = 0;
    enum { NeedEmpty, NeedLift, NeedWater } refill = NeedEmpty;

    void setInterval(uint32_t milliseconds, uint32_t now) {
        interval = milliseconds;
        if (phase == Phase::Waiting) since = now;
    }

    void startInterval(uint32_t now) {
        phase = Phase::Waiting;
        since = now;
        refill = NeedEmpty;
    }

    void waitForRefill(Cup cup, uint32_t now) {
        phase = Phase::RefillDelay;
        since = now;
        refill = cup == Cup::Empty ? NeedLift : NeedEmpty;
    }

    void update(Cup cup, uint32_t now) {
        if (!interval || cup == Cup::Unknown) return;

        if (phase == Phase::Waiting) {
            if (uint32_t(now - since) < interval) return;
            if (cup == Cup::Water) phase = Phase::Drinking;
            else waitForRefill(cup, now);
        } else if (phase == Phase::Drinking && cup == Cup::Empty) {
            waitForRefill(cup, now);
        }

        if (phase != Phase::RefillDelay && phase != Phase::Refilling) return;

        // Count a refill during the quiet minute too.
        if (refill == NeedEmpty && cup == Cup::Empty) refill = NeedLift;
        else if (refill == NeedLift && cup == Cup::Absent) refill = NeedWater;
        else if (refill == NeedWater && cup == Cup::Empty) refill = NeedLift;
        else if (refill == NeedWater && cup == Cup::Water) {
            startInterval(now);
            return;
        }

        if (phase == Phase::RefillDelay && uint32_t(now - since) >= 60000) {
            phase = Phase::Refilling;
        }
    }

    bool beep(Cup cup) const {
        return phase == Phase::Refilling ||
               (phase == Phase::Drinking && cup == Cup::Water);
    }
};
