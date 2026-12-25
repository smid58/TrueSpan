#pragma once

#include <chrono>
#include <optional>

namespace truespan 
{

    using TimePoint = std::chrono::sys_seconds;

    class TimeInterval {
        public:
            TimeInterval(TimePoint start, TimePoint end);

            TimePoint start() const;
            TimePoint end() const;
            std::chrono::seconds duration() const;
            bool contains(TimePoint t) const;
            bool overlaps(const TimeInterval &other) const;
            std::optional<TimeInterval> intersection(const TimeInterval &other) const;

        private:
            TimePoint m_start;
            TimePoint m_end;
    };

}