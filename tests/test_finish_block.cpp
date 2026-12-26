#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>

#include "truespan/WorkBlock.h"

using truespan::TimeInterval;
using truespan::TimePoint;
using truespan::WorkBlock;

// Time of day on a fixed date, so tests read like a calendar.
static TimePoint at(int hour, int minute = 0) {
    return std::chrono::sys_days{std::chrono::year{2027} / 1 / 4}
         + std::chrono::hours{hour} + std::chrono::minutes{minute};
}

static bool rejectsFinish(WorkBlock block, TimePoint when) {
    try {
        block.finish(when);
    } catch (const std::invalid_argument &) {
        return true;
    }
    return false;
}

int main() {
    WorkBlock call("Phone call", TimeInterval(at(10), at(10, 10)));

    // Until it is finished, a block is active for its whole planned time
    assert(!call.isFinished());
    assert(call.activeInterval().start() == at(10));
    assert(call.activeInterval().end() == at(10, 10));

    // The finish must be after the start
    assert(rejectsFinish(call, at(9, 59)));
    assert(rejectsFinish(call, at(10)));
    WorkBlock late = call;
    late.finish(at(10, 25));
    assert(late.activeInterval().end() == at(10, 25));
    assert(!rejectsFinish(call, at(10, 10)));

    // Finishing early shortens the active time, the plan stays the same
    call.finish(at(10, 4));
    assert(call.isFinished());
    assert(call.activeInterval().start() == at(10));
    assert(call.activeInterval().end() == at(10, 4));
    assert(call.interval().end() == at(10, 10));

    // Moving a block means it will happen again, so it is not finished
    call.moveTo(TimeInterval(at(15), at(15, 10)));
    assert(!call.isFinished());
    assert(call.activeInterval().start() == at(15));
    assert(call.activeInterval().end() == at(15, 10));

    std::cout << "All finish tests passed\n";
}
