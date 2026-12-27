#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>

#include "truespan/FocusSession.h"

using namespace std::chrono_literals;
using truespan::FocusSession;
using truespan::TimePoint;

static TimePoint at(long long seconds) {
    return TimePoint{std::chrono::seconds{seconds}};
}

// load must refuse the data and leave the session as it was.
static bool refuses(FocusSession &session, const std::string &data) {
    const std::string before = session.save();
    try {
        session.load(data);
    } catch (const std::invalid_argument &) {
        return session.save() == before;
    }
    return false;
}

int main() {
    // Everything at once: finished block, running block, tasks, both kinds of pause.
    FocusSession original;
    original.start("Linear algebra", 10min, at(1000));
    original.current().checklist().add("Read chapter 2");
    original.current().checklist().add("Exercises");
    original.current().checklist().setDone(1, true);
    original.pause(at(1100));
    original.resume(at(1160));
    original.finish(at(1300));
    original.start("Read \"Dune\"", 5min, at(2000));
    original.pause(at(2050));

    FocusSession copy;
    copy.load(original.save());

    assert(copy.save() == original.save());
    assert(copy.calendar().size() == 2);
    assert(copy.isRunning());
    assert(copy.isPaused());
    assert(copy.current().title() == "Read \"Dune\"");
    assert(copy.effectiveTimeSoFar(at(2500)) == 50s);

    // The loaded session keeps working.
    copy.resume(at(2100));
    assert(copy.finish(at(2200)) == 150s);
    assert(copy.totalEffectiveTime() == 390s);   // 240 + 150

    // Loading replaces what was there before.
    copy.load("truespan 1\n");
    assert(copy.calendar().size() == 0);
    assert(!copy.isRunning());
    assert(!copy.isPaused());

    // Damaged data.
    assert(refuses(original, ""));
    assert(refuses(original, "hello"));
    assert(refuses(original, "truespan 2\n"));                          // unknown version
    assert(refuses(original, "truespan 1\nbanana\n"));                  // unknown word
    assert(refuses(original, "truespan 1\nblock 1000\n"));              // missing end and title
    assert(refuses(original, "truespan 1\nblock abc 1600 \"A\"\n"));    // not a number
    assert(refuses(original, "truespan 1\nblock 1600 1000 \"A\"\n"));   // ends before it starts
    assert(refuses(original, "truespan 1\ntask 1 \"A\"\n"));            // task without a block
    assert(refuses(original, "truespan 1\nfinished 1300\n"));           // finished without a block
    assert(refuses(original, "truespan 1\nrunning\n"));                 // running without a block
    assert(refuses(original, "truespan 1\nblock 1000 1600 \"A\"\nbanana\n"));

    std::cout << "All load tests passed\n";
}
