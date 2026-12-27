#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <chrono>
#include <iostream>

#include "truespan/FocusSession.h"

using namespace std::chrono_literals;
using truespan::FocusSession;
using truespan::TimePoint;

// Seconds since 1970, so the saved numbers are easy to read.
static TimePoint at(long long seconds) {
    return TimePoint{std::chrono::seconds{seconds}};
}

int main() {
    FocusSession session;

    // Empty session: only the version line.
    assert(session.save() == "truespan 1\n");

    // Running block with tasks.
    session.start("Linear algebra", 10min, at(1000));
    session.current().checklist().add("Read chapter 2");
    session.current().checklist().add("Exercises");
    session.current().checklist().setDone(0, true);
    assert(session.save() ==
           "truespan 1\n"
           "block 1000 1600 \"Linear algebra\"\n"
           "task 1 \"Read chapter 2\"\n"
           "task 0 \"Exercises\"\n"
           "running\n");

    // Pause that is still going on.
    session.pause(at(1100));
    assert(session.save() ==
           "truespan 1\n"
           "block 1000 1600 \"Linear algebra\"\n"
           "task 1 \"Read chapter 2\"\n"
           "task 0 \"Exercises\"\n"
           "running\n"
           "paused 1100\n");

    // Finished pause and finished block, then a second block.
    // Quotes in the title must be escaped, std::quoted does that.
    session.resume(at(1160));
    session.finish(at(1300));
    session.start("Read \"Dune\"", 5min, at(2000));
    assert(session.save() ==
           "truespan 1\n"
           "block 1000 1600 \"Linear algebra\"\n"
           "finished 1300\n"
           "task 1 \"Read chapter 2\"\n"
           "task 0 \"Exercises\"\n"
           "block 2000 2300 \"Read \\\"Dune\\\"\"\n"
           "running\n"
           "pause 1100 1160\n");

    std::cout << "All save tests passed\n";
}
