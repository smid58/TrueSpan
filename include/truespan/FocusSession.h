#pragma once

#include "truespan/Calendar.h"

#include <chrono>
#include <optional>
#include <string>
#include <vector>

namespace truespan
{

class FocusSession
{
    public:

        void start(const std::string &text, std::chrono::minutes planned, TimePoint now);
        
        bool isRunning() const;
        WorkBlock& current();

        std::chrono::seconds effectiveTimeSoFar(TimePoint now) const;
        std::chrono::seconds finish(TimePoint now);

        const Calendar& calendar() const;
        std::chrono::seconds totalEffectiveTime() const;

        void pause(TimePoint now);
        void resume(TimePoint now);
        bool isPaused() const;

    private:

        Calendar m_calendar;
        std::optional<BlockId> m_CurrentId;
        std::vector<TimeInterval> m_Interruptions;
        std::optional<TimePoint> m_PausedAt;

};

}