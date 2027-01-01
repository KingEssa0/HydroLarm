#include <assert.h>
#include <initializer_list>
#include <stdio.h>
#include "../include/reminder.h"

int main() {
    Reminder drink;
    drink.setInterval(180 * 60000UL, 100);
    const uint32_t due = 100 + 180 * 60000UL;
    drink.update(Cup::Water, due - 1);
    assert(drink.phase == Phase::Waiting && !drink.beep(Cup::Water));
    drink.update(Cup::Water, due);
    assert(drink.phase == Phase::Drinking && drink.beep(Cup::Water));
    drink.update(Cup::Absent, due + 1000);
    assert(drink.phase == Phase::Drinking && !drink.beep(Cup::Absent));
    drink.update(Cup::Water, due + 2000);
    assert(drink.phase == Phase::Drinking && drink.beep(Cup::Water));
    drink.update(Cup::Absent, due + 3000);
    drink.update(Cup::Empty, due + 4000);
    assert(drink.phase == Phase::RefillDelay && !drink.beep(Cup::Empty));
    drink.update(Cup::Empty, due + 63999);
    assert(drink.phase == Phase::RefillDelay);
    drink.update(Cup::Empty, due + 64000);
    assert(drink.phase == Phase::Refilling && drink.beep(Cup::Empty));
    drink.update(Cup::Absent, due + 65000);
    assert(drink.beep(Cup::Absent));
    drink.update(Cup::Water, due + 66000);
    assert(drink.phase == Phase::Waiting && !drink.beep(Cup::Water));
    drink.update(Cup::Water, due + 66000 + drink.interval - 1);
    assert(drink.phase == Phase::Waiting);
    drink.update(Cup::Water, due + 66000 + drink.interval);
    assert(drink.phase == Phase::Drinking);

    // Empty and absent cups both get a quiet minute, not another full interval.
    for (Cup initial : {Cup::Empty, Cup::Absent}) {
        Reminder refill;
        refill.setInterval(60000, 0);
        refill.update(initial, 60000);
        assert(refill.phase == Phase::RefillDelay && !refill.beep(initial));
        refill.update(initial, 119999);
        assert(refill.phase == Phase::RefillDelay);
        refill.update(initial, 120000);
        assert(refill.phase == Phase::Refilling && refill.beep(initial));
    }

    Reminder early;
    early.setInterval(60000, 0);
    early.update(Cup::Empty, 60000);
    early.update(Cup::Absent, 70000);
    early.update(Cup::Water, 80000);
    assert(early.phase == Phase::Waiting && early.since == 80000);
    early.update(Cup::Water, 120000);
    assert(early.phase == Phase::Waiting && !early.beep(Cup::Water));

    // A water reading alone cannot bypass empty -> lifted -> filled.
    Reminder sequence;
    sequence.setInterval(1000, 0);
    sequence.update(Cup::Absent, 1000);
    sequence.update(Cup::Water, 61000);
    assert(sequence.phase == Phase::Refilling && sequence.beep(Cup::Water));
    sequence.update(Cup::Empty, 62000);
    sequence.update(Cup::Water, 63000);
    assert(sequence.phase == Phase::Refilling);
    sequence.update(Cup::Absent, 64000);
    sequence.update(Cup::Empty, 65000);
    sequence.update(Cup::Water, 66000);
    assert(sequence.phase == Phase::Refilling);
    sequence.update(Cup::Absent, 67000);
    sequence.update(Cup::Unknown, 68000);
    assert(sequence.phase == Phase::Refilling);
    sequence.update(Cup::Water, 69000);
    assert(sequence.phase == Phase::Waiting);

    Reminder wrapping;
    uint32_t start = UINT32_MAX - 1000;
    wrapping.setInterval(2000, start);
    wrapping.update(Cup::Water, uint32_t(start + 1999));
    assert(wrapping.phase == Phase::Waiting);
    wrapping.update(Cup::Water, uint32_t(start + 2000));
    assert(wrapping.phase == Phase::Drinking);
    wrapping.setInterval(5000, 1100);
    assert(wrapping.phase == Phase::Drinking); // Changing settings does not silence a reminder.
    wrapping.update(Cup::Empty, UINT32_MAX - 100);
    wrapping.update(Cup::Empty, uint32_t(UINT32_MAX - 100 + 59999UL));
    assert(wrapping.phase == Phase::RefillDelay);
    wrapping.update(Cup::Empty, uint32_t(UINT32_MAX - 100 + 60000UL));
    assert(wrapping.phase == Phase::Refilling);

    Reminder off;
    off.update(Cup::Water, 100000);
    assert(off.phase == Phase::Waiting && !off.beep(Cup::Water));
    assert(classifyCup(0.03f) == Cup::Absent);
    assert(classifyCup(-0.03f) == Cup::Absent);
    assert(classifyCup(1.04f) == Cup::Empty);
    assert(classifyCup(1.20f) == Cup::Water);
    assert(classifyCup(0.50f) == Cup::Unknown);
    assert(classifyCup(-1.0f) == Cup::Unknown);
    puts("Reminder flow tests passed.");
}
