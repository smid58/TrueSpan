#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>

#include "truespan/Calendar.h"

using namespace std::chrono_literals;
using truespan::BlockId;
using truespan::Calendar;
using truespan::TimeInterval;
using truespan::TimePoint;
using truespan::WorkBlock;

// Time of day on a fixed date, so tests read like a calendar.
static TimePoint at(int hour, int minute = 0) {
    return std::chrono::sys_days{std::chrono::year{2027} / 1 / 4}
         + std::chrono::hours{hour} + std::chrono::minutes{minute};
}

int main() {
    Calendar calendar;
    const BlockId study = calendar.add(WorkBlock("Study", TimeInterval(at(9), at(11))));
    assert(calendar.effectiveTimeOf(study, {}) == 2h);

    // The call starts later, so its ten minutes belong to the call
    const BlockId call = calendar.add(WorkBlock("Phone call", TimeInterval(at(10), at(10, 10))));
    assert(calendar.effectiveTimeOf(study, {}) == 110min);
    assert(calendar.effectiveTimeOf(call, {}) == 10min);

    // Finished after four minutes: the other six go back to studying
    calendar.at(call).finish(at(10, 4));
    assert(calendar.effectiveTimeOf(call, {}) == 4min);
    assert(calendar.effectiveTimeOf(study, {}) == 116min);

    // Interruptions are subtracted, but never twice for the same minute
    assert(calendar.effectiveTimeOf(study, {{at(9, 30), at(9, 40)}}) == 106min);
    assert(calendar.effectiveTimeOf(study, {{at(10, 2), at(10, 6)}}) == 114min);
    assert(calendar.effectiveTimeOf(call, {{at(10, 2), at(10, 6)}}) == 2min);

    // Finishing the study block early shortens it as well
    calendar.at(study).finish(at(10, 30));
    assert(calendar.effectiveTimeOf(study, {}) == 86min);

    // Same start: the block added later wins
    const BlockId first = calendar.add(WorkBlock("Write", TimeInterval(at(14), at(15))));
    const BlockId second = calendar.add(WorkBlock("Print", TimeInterval(at(14), at(14, 20))));
    assert(calendar.effectiveTimeOf(first, {}) == 40min);
    assert(calendar.effectiveTimeOf(second, {}) == 20min);

    // Unknown ids are rejected
    bool rejected = false;
    try {
        calendar.effectiveTimeOf(second + 1, {});
    } catch (const std::out_of_range &) {
        rejected = true;
    }
    assert(rejected);

    std::cout << "All Calendar time tests passed\n";
}
