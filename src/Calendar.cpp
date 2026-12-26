#include "truespan/Calendar.h"
#include "truespan/EffectiveTime.h"

#include <algorithm>
#include <stdexcept>

namespace truespan
{
    BlockId Calendar::add(WorkBlock w)
    {
        m_calendar.emplace(m_blockNextId, w);
        return m_blockNextId++;
    }

    BlockId Calendar::size() const 
    {
        return m_calendar.size();
    }

    WorkBlock& Calendar::at(const BlockId &id) 
    {
        return m_calendar.at(id);
    }
    const WorkBlock& Calendar::at(const BlockId &id) const 
    {
        return m_calendar.at(id);
    }

    std::vector<BlockId> Calendar::conflictsOf(const BlockId &id) const
    {
        if (m_calendar.find(id) == m_calendar.end()) {throw std::out_of_range("Invalid id");}

        std::vector<BlockId> colliders;
        const WorkBlock &target = at(id);

        for (const auto &[curr, block] : m_calendar)
        {
            if (curr == id) {continue;}
            if (block.collidesWith(target)) {colliders.push_back(curr);}
        }

        return colliders;
    }

    void Calendar::move(const BlockId &id, TimeInterval interval)
    {
        m_calendar.at(id).moveTo(interval);
    }

    void Calendar::remove(const BlockId &id)
    {
        if (m_calendar.erase(id) == 0) {throw std::out_of_range("Invalid id");}
    }

    std::vector<BlockId> Calendar::idsByStart() const
    {
        std::vector<BlockId> ids;

        for (const auto &[currId, block] : m_calendar) {ids.push_back(currId);}

        std::sort(ids.begin(), ids.end(), [this](BlockId a, BlockId b) 
        {
            TimePoint startA = at(a).interval().start();
            TimePoint startB = at(b).interval().start();

            if (startA != startB) {return startA < startB;}
            return a < b;
        });

        return ids;
    }

    std::vector<BlockId> Calendar::unfinishedAt(TimePoint now) const
    {
        std::vector<BlockId> unfinished;

        for (const auto &[currId, currBlock] : m_calendar)
        {
            if((currBlock.checklist().doneCount() < currBlock.checklist().size()) && currBlock.interval().end() <= now) {unfinished.push_back(currId);}
        }

        return unfinished;
    }

    std::chrono::seconds Calendar::effectiveTimeOf(const BlockId &id, std::vector<TimeInterval> interruptions) const
    {
        const TimeInterval mine = m_calendar.at(id).activeInterval();

        for (const auto &[otherId, other] : m_calendar)
        {
            if (otherId == id) {continue;}

            const TimeInterval theirs = other.activeInterval();

            bool startsLater = mine.start() < theirs.start();
            bool sameStartButNewer = mine.start() == theirs.start() && id < otherId;
            
            if (startsLater || sameStartButNewer) {interruptions.push_back(theirs);}
        }

        return effectiveTime(mine, interruptions);
    }

}