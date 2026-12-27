#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>

#include "truespan/FocusSession.h"

using namespace std::chrono_literals;
using truespan::FocusSession;
using truespan::TimePoint;

// Time of day on a fixed date, so tests read like a calendar.
static TimePoint at(int hour, int minute = 0) {
    return std::chrono::sys_days{std::chrono::year{2027} / 1 / 4}
         + std::chrono::hours{hour} + std::chrono::minutes{minute};
}

template <typename Exception, typename Action>
static bool throws(Action action) {
    try {
        action();
    } catch (const Exception &) {
        return true;
    }
    return false;
}

int main() {
    FocusSession session;

    // Nothing is running yet
    assert(!session.isRunning());
    assert(session.calendar().size() == 0);
    assert(throws<std::logic_error>([&] { session.current(); }));
    assert(throws<std::logic_error>([&] { session.finish(at(9)); }));
    assert(throws<std::logic_error>([&] { session.effectiveTimeSoFar(at(9)); }));

    // A block that cannot be created leaves the session unchanged
    assert(throws<std::invalid_argument>([&] { session.start("", 60min, at(9)); }));
    assert(throws<std::invalid_argument>([&] { session.start("Study", 0min, at(9)); }));
    assert(!session.isRunning());
    assert(session.calendar().size() == 0);

    // Starting a block
    session.start("Study", 60min, at(9));
    assert(session.isRunning());
    assert(session.calendar().size() == 1);
    assert(session.current().title() == "Study");
    assert(session.current().interval().start() == at(9));
    assert(session.current().interval().end() == at(10));

    // The running block can be changed
    session.current().checklist().add("Read chapter 3");
    assert(session.current().checklist().size() == 1);

    // Only one block runs at a time
    assert(throws<std::logic_error>([&] { session.start("Lunch", 30min, at(9, 10)); }));
    assert(session.current().title() == "Study");

    // Measuring goes on until the block is finished, even past its plan
    assert(session.effectiveTimeSoFar(at(9)) == 0s);
    assert(session.effectiveTimeSoFar(at(9, 20)) == 20min);
    assert(session.effectiveTimeSoFar(at(10, 15)) == 75min);

    // Finishing
    assert(session.finish(at(10, 15)) == 75min);
    assert(!session.isRunning());
    assert(throws<std::logic_error>([&] { session.current(); }));

    // The next block, finished earlier than planned
    session.start("Phone call", 10min, at(11));
    assert(session.finish(at(11, 4)) == 4min);
    assert(session.calendar().size() == 2);
    assert(session.totalEffectiveTime() == 79min);

    std::cout << "All FocusSession tests passed\n";
}
