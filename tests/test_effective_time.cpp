#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <chrono>
#include <iostream>
#include <vector>

#include "truespan/EffectiveTime.h"

using namespace std::chrono_literals;
using truespan::effectiveTime;
using truespan::mergeIntervals;
using truespan::TimeInterval;
using truespan::TimePoint;

// Time of day on a fixed date, so tests read like a calendar.
static TimePoint at(int hour, int minute = 0) {
    return std::chrono::sys_days{std::chrono::year{2027} / 1 / 4}
         + std::chrono::hours{hour} + std::chrono::minutes{minute};
}

static bool same(const TimeInterval &interval, TimePoint start, TimePoint end) {
    return interval.start() == start && interval.end() == end;
}

int main() {
    // Merging: nothing to merge
    assert(mergeIntervals({}).empty());

    // Separate intervals stay separate and come out sorted
    const auto separate = mergeIntervals({{at(10), at(11)}, {at(8), at(9)}});
    assert(separate.size() == 2);
    assert(same(separate[0], at(8), at(9)));
    assert(same(separate[1], at(10), at(11)));

    // Overlapping and touching intervals become one
    const auto joined = mergeIntervals({{at(9), at(10)}, {at(9, 30), at(10, 30)}, {at(10, 30), at(11)}});
    assert(joined.size() == 1);
    assert(same(joined[0], at(9), at(11)));

    // A short interval inside a long one must not shorten it
    const auto nested = mergeIntervals({{at(9), at(12)}, {at(10), at(10, 30)}, {at(11), at(11, 30)}});
    assert(nested.size() == 1);
    assert(same(nested[0], at(9), at(12)));

    // Effective time
    const TimeInterval block(at(9), at(11));
    assert(effectiveTime(block, {}) == 2h);
    assert(effectiveTime(block, {{at(9, 30), at(9, 45)}}) == 105min);

    // Overlapping interruptions are counted only once
    assert(effectiveTime(block, {{at(9, 30), at(10)}, {at(9, 45), at(10, 15)}}) == 75min);

    // Only the part inside the block counts
    assert(effectiveTime(block, {{at(8, 30), at(9, 10)}, {at(10, 50), at(11, 30)}}) == 100min);
    assert(effectiveTime(block, {{at(7), at(8)}, {at(11), at(12)}}) == 2h);

    // An interruption can cover the whole block
    assert(effectiveTime(block, {{at(8), at(12)}}) == 0s);

    std::cout << "All EffectiveTime tests passed\n";
}
