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

    // Pausing needs a running block
    assert(!session.isPaused());
    assert(throws<std::logic_error>([&] { session.pause(at(9)); }));
    assert(throws<std::logic_error>([&] { session.resume(at(9)); }));

    session.start("Study", 120min, at(9));
    assert(throws<std::logic_error>([&] { session.resume(at(9, 5)); }));

    // While paused, the effective time stands still
    session.pause(at(9, 30));
    assert(session.isPaused());
    assert(throws<std::logic_error>([&] { session.pause(at(9, 35)); }));
    assert(session.effectiveTimeSoFar(at(9, 30)) == 30min);
    assert(session.effectiveTimeSoFar(at(9, 40)) == 30min);

    // After resuming it runs again
    session.resume(at(9, 45));
    assert(!session.isPaused());
    assert(session.effectiveTimeSoFar(at(9, 45)) == 30min);
    assert(session.effectiveTimeSoFar(at(10)) == 45min);

    // A pause that ends in the same second is harmless
    session.pause(at(10));
    session.resume(at(10));
    assert(session.effectiveTimeSoFar(at(10)) == 45min);

    // Finishing during a pause ends the pause as well
    session.pause(at(10, 30));
    assert(session.finish(at(11)) == 75min);
    assert(!session.isPaused());
    assert(!session.isRunning());

    // The next block starts without a pause and keeps the earlier result
    session.start("Read", 30min, at(12));
    assert(!session.isPaused());
    session.pause(at(12, 10));
    session.resume(at(12, 15));
    assert(session.finish(at(12, 30)) == 25min);
    assert(session.totalEffectiveTime() == 100min);

    std::cout << "All pause tests passed\n";
}
