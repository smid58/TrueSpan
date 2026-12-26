#pragma once

#include <vector>
#include <chrono>

#include "truespan/TimeInterval.h"

namespace truespan
{

    std::vector<TimeInterval> mergeIntervals(std::vector<TimeInterval> intervals);

    std::chrono::seconds effectiveTime(const TimeInterval &block, const std::vector<TimeInterval> &interruptions);

}