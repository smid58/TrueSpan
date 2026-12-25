#include "truespan/TimeInterval.h"

#include <stdexcept>
#include <algorithm>

namespace truespan 
{

    TimeInterval::TimeInterval(TimePoint start, TimePoint end) : m_start(start), m_end(end) 
    {
        if (end <= start) {throw std::invalid_argument("end must be after start");}
    }

    TimePoint TimeInterval::start() const {return m_start;}
    TimePoint TimeInterval::end() const {return m_end;}

    std::chrono::seconds TimeInterval::duration() const {return (TimeInterval::end() - TimeInterval::start());}

    bool TimeInterval::contains(TimePoint t) const 
    {   
        if (TimeInterval::start() <= t && TimeInterval::end() > t) {return true;}
        return false;
    }

    bool TimeInterval::overlaps(const TimeInterval &other) const
    {
        bool before = TimeInterval::end() <= other.TimeInterval::start();
        bool after = TimeInterval::start() >= other.TimeInterval::end();

        return !before && !after;
    }

    std::optional<TimeInterval> TimeInterval::intersection(const TimeInterval &other) const
    {
        if (!TimeInterval::overlaps(other)) {return std::nullopt;}

        TimePoint IntStart =  std::max(TimeInterval::start(), other.TimeInterval::start());
        TimePoint IntEnd = std::min(TimeInterval::end(), other.TimeInterval::end());

        return TimeInterval(IntStart, IntEnd);
    }

}