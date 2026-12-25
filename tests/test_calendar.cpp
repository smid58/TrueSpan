#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "truespan/Calendar.h"

using truespan::BlockId;
using truespan::Calendar;
using truespan::TimeInterval;
using truespan::TimePoint;
using truespan::WorkBlock;

using Ids = std::vector<BlockId>;

// Time of day on a fixed date, so tests read like a calendar.
static TimePoint at(int hour, int minute = 0) {
    return std::chrono::sys_days{std::chrono::year{2027} / 1 / 4}
         + std::chrono::hours{hour} + std::chrono::minutes{minute};
}

template <typename Action>
static bool throwsOutOfRange(Action action) {
    try {
        action();
    } catch (const std::out_of_range &) {
        return true;
    }
    return false;
}

int main() {
    Calendar calendar;
    assert(calendar.size() == 0);
    assert(calendar.idsByStart().empty());

    // Part A: adding and reading blocks
    const BlockId lunch = calendar.add(WorkBlock("Lunch", TimeInterval(at(11), at(12))));
    const BlockId study = calendar.add(WorkBlock("Study", TimeInterval(at(9), at(11))));
    assert(calendar.size() == 2);
    assert(lunch != study);
    assert(calendar.at(study).title() == "Study");
    assert(calendar.at(lunch).title() == "Lunch");
    calendar.at(study).checklist().add("Read chapter 3");
    const Calendar &view = calendar;
    assert(view.at(study).checklist().size() == 1);

    // Blocks that only touch do not conflict
    assert(view.conflictsOf(study).empty());

    // Overlapping blocks are allowed, but reported on both sides
    const BlockId call = calendar.add(WorkBlock("Phone call", TimeInterval(at(10), at(10, 10))));
    assert(calendar.size() == 3);
    assert(view.conflictsOf(study) == Ids{call});
    assert(view.conflictsOf(call) == Ids{study});
    assert(view.conflictsOf(lunch).empty());

    // Part B: order of the day, regardless of the order of adding
    assert((view.idsByStart() == Ids{study, call, lunch}));

    // Moving a block
    calendar.move(call, TimeInterval(at(8), at(8, 10)));
    assert(view.at(call).interval().start() == at(8));
    assert(view.conflictsOf(study).empty());
    assert((view.idsByStart() == Ids{call, study, lunch}));

    // Unfinished blocks: already over, with an item that is not done
    assert(view.unfinishedAt(at(10, 59)).empty());
    assert(view.unfinishedAt(at(11)) == Ids{study});
    assert(view.unfinishedAt(at(18)) == Ids{study});
    calendar.at(study).checklist().setDone(0, true);
    assert(view.unfinishedAt(at(18)).empty());

    // Removing a block; its id is never used again
    calendar.remove(call);
    assert(calendar.size() == 2);
    assert((view.idsByStart() == Ids{study, lunch}));
    const BlockId reading = calendar.add(WorkBlock("Reading", TimeInterval(at(20), at(21))));
    assert(reading != call && reading != study && reading != lunch);

    // Unknown ids are rejected everywhere
    assert(throwsOutOfRange([&] { view.at(call); }));
    assert(throwsOutOfRange([&] { calendar.at(call); }));
    assert(throwsOutOfRange([&] { calendar.move(call, TimeInterval(at(1), at(2))); }));
    assert(throwsOutOfRange([&] { calendar.remove(call); }));
    assert(throwsOutOfRange([&] { view.conflictsOf(call); }));

    std::cout << "All Calendar tests passed\n";
}
