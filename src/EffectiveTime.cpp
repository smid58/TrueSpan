#include "truespan/EffectiveTime.h"

#include <algorithm>
#include <optional>

namespace truespan
{
    std::vector<TimeInterval> mergeIntervals(std::vector<TimeInterval> intervals)
    {   
        std::sort(intervals.begin(), intervals.end(), [](TimeInterval A, TimeInterval B) {
            return A.start() < B.start();
        });

        std::vector<TimeInterval> merged;
        for (const TimeInterval &current : intervals)
        {
            if (!merged.empty() && current.start() <= merged.back().end())
            {
                TimePoint newEnd = std::max(current.end(), merged.back().end());
                merged.back() = TimeInterval(merged.back().start(), newEnd);
            }

            else {merged.push_back(current);}
        }

        return merged;
    }

    std::chrono::seconds effectiveTime(const TimeInterval &block, const std::vector<TimeInterval> &interruptions)
    {
        std::chrono::seconds result = block.duration();

        for (const TimeInterval &interruption : mergeIntervals(interruptions))
        {
            std::optional<TimeInterval> common = block.intersection(interruption);
            if (common.has_value()) {result -= common->duration();}
        }

        return result;
    }

}

