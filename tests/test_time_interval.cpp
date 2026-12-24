#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>

#include "truespan/TimeInterval.h"

using namespace std::chrono_literals;
using truespan::TimeInterval;
using truespan::TimePoint;

// Time of day on a fixed date, so tests read like a calendar.
static TimePoint at(int hour, int minute = 0) {
    return std::chrono::sys_days{std::chrono::year{2027} / 1 / 4}
         + std::chrono::hours{hour} + std::chrono::minutes{minute};
}

static bool rejects(TimePoint start, TimePoint end) {
    try {
        TimeInterval interval(start, end);
    } catch (const std::invalid_argument &) {
        return true;
    }
    return false;
}

int main() {
    const TimeInterval work(at(9), at(11));

    // Construction
    assert(work.start() == at(9));
    assert(work.end() == at(11));
    assert(work.duration() == 2h);
    assert(rejects(at(11), at(9)));
    assert(rejects(at(9), at(9)));

    // The start belongs to the interval, the end does not
    assert(work.contains(at(9)));
    assert(work.contains(at(10, 59)));
    assert(!work.contains(at(11)));
    assert(!work.contains(at(8, 59)));

    // Overlap
    const TimeInterval late(at(10, 30), at(12));
    const TimeInterval next(at(11), at(12));
    const TimeInterval inside(at(9, 30), at(10));
    assert(work.overlaps(late) && late.overlaps(work));
    assert(work.overlaps(inside) && inside.overlaps(work));
    assert(work.overlaps(work));
    assert(!work.overlaps(next) && !next.overlaps(work));

    // Intersection
    const auto common = work.intersection(late);
    assert(common.has_value());
    assert(common->start() == at(10, 30));
    assert(common->end() == at(11));
    const auto whole = inside.intersection(work);
    assert(whole.has_value());
    assert(whole->start() == at(9, 30));
    assert(whole->end() == at(10));
    assert(!work.intersection(next).has_value());

    std::cout << "All TimeInterval tests passed\n";
}
