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

int main() {
    WorkBlock study("Study algorithms", TimeInterval(at(9), at(11)));

    // Construction
    assert(study.title() == "Study algorithms");
    assert(study.interval().start() == at(9));
    assert(study.interval().end() == at(11));
    assert(study.checklist().size() == 0);

    bool rejected = false;
    try {
        WorkBlock unnamed("", TimeInterval(at(9), at(11)));
    } catch (const std::invalid_argument &) {
        rejected = true;
    }
    assert(rejected);

    // The checklist can be changed through the block
    study.checklist().add("Read chapter 3");
    study.checklist().setDone(0, true);
    assert(study.checklist().isComplete());

    // A const block can still be read
    const WorkBlock &view = study;
    assert(view.title() == "Study algorithms");
    assert(view.checklist().size() == 1);

    // Collisions
    const WorkBlock meeting("Meeting", TimeInterval(at(10, 30), at(12)));
    const WorkBlock lunch("Lunch", TimeInterval(at(11), at(12)));
    assert(study.collidesWith(meeting) && meeting.collidesWith(study));
    assert(!study.collidesWith(lunch) && !lunch.collidesWith(study));

    // Moving a block keeps its title and checklist
    study.moveTo(TimeInterval(at(13), at(15)));
    assert(study.interval().start() == at(13));
    assert(study.interval().end() == at(15));
    assert(study.title() == "Study algorithms");
    assert(study.checklist().size() == 1);
    assert(!study.collidesWith(meeting));

    std::cout << "All WorkBlock tests passed\n";
}
