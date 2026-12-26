#include "truespan/FocusSession.h"
#include "truespan/EffectiveTime.h"

#include <stdexcept>

namespace truespan
{
    void FocusSession::start(const std::string &text, std::chrono::minutes planned, TimePoint now)
    {
        if (isRunning()) {throw std::logic_error("something else is already running");}

        WorkBlock starting{text, {now, now + planned}};
        m_CurrentId = m_calendar.add(starting);
    }
        
    bool FocusSession::isRunning() const {return m_CurrentId.has_value();}
    WorkBlock& FocusSession::current()
    {
        if (!m_CurrentId.has_value()) {throw std::logic_error("no current block running");}
        return m_calendar.at(*m_CurrentId);
    }

    std::chrono::seconds FocusSession::effectiveTimeSoFar(TimePoint now) const
    {
        if (!isRunning()) {throw std::logic_error("nothing running");}

        if (now == m_calendar.at(*m_CurrentId).interval().start()) {return std::chrono::seconds(0);}

        std::vector<TimeInterval> interruptions = m_Interruptions;
        if (isPaused() && *m_PausedAt < now) {interruptions.push_back({*m_PausedAt, now});}

        return effectiveTime({m_calendar.at(*m_CurrentId).interval().start(), now}, interruptions);
    }

    std::chrono::seconds FocusSession::finish(TimePoint now)
    {
        if (!isRunning()) {throw std::logic_error("nothing running");}

        const BlockId id = *m_CurrentId;
        m_calendar.at(id).finish(now);

        if (isPaused()) {resume(now);}

        m_CurrentId.reset();

        return m_calendar.effectiveTimeOf(id, m_Interruptions);
    }

    const Calendar& FocusSession::calendar() const {return m_calendar;}

    std::chrono::seconds FocusSession::totalEffectiveTime() const
    {
        std::chrono::seconds total(0);

        for (BlockId id : m_calendar.idsByStart())
        {
            total += m_calendar.effectiveTimeOf(id, m_Interruptions);
        }
        
        return total;
    }

    void FocusSession::pause(TimePoint now)
    {
        if (!isRunning()) {throw std::logic_error("no process running");}
        if (isPaused()) {throw std::logic_error("already paused");}

        m_PausedAt = now;
    }

    void FocusSession::resume(TimePoint now)
    {
        if (!isRunning()) {throw std::logic_error("no process running");}
        if (!isPaused()) {throw std::logic_error("already not paused");}

        if (*m_PausedAt < now) {m_Interruptions.push_back({*m_PausedAt, now});}
        m_PausedAt.reset();
    }

    bool FocusSession::isPaused() const {return m_PausedAt.has_value();}

}