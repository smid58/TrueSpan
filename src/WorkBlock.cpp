#include "truespan/WorkBlock.h"

#include <stdexcept>

namespace truespan
{

    WorkBlock::WorkBlock(const std::string &title, TimeInterval interval) : m_Title(title), m_Interval(interval)
    {
        if (title.empty()) {throw std::invalid_argument("Add text to title");}
    }

    const std::string& WorkBlock::title() const
    {
        return m_Title;
    }
    TimeInterval WorkBlock::interval() const {return m_Interval;}

    Checklist& WorkBlock::checklist() {return m_Checklist;}
    const Checklist& WorkBlock::checklist() const {return m_Checklist;}

    bool WorkBlock::collidesWith(const WorkBlock &other) const
    {
        return m_Interval.overlaps(other.m_Interval);
    }

    void WorkBlock::moveTo(TimeInterval interval) {m_Interval = interval;  m_FinishedAt.reset();}

    void WorkBlock::finish(TimePoint when)
    {
        if (when <= m_Interval.start()) {throw std::invalid_argument("cant end task before start");}
        m_FinishedAt = when;
    }

    bool WorkBlock::isFinished() const {return m_FinishedAt.has_value();}

    TimeInterval WorkBlock::activeInterval() const
    {
        if (!isFinished()) {return m_Interval;}
        return TimeInterval(m_Interval.start(), *m_FinishedAt);
    }

}