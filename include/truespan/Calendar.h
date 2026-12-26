#pragma once

#include <cstddef>
#include <map>
#include <vector>
#include "truespan/WorkBlock.h"

namespace truespan
{

using BlockId = std::size_t;

class Calendar
{
    
    public:

        BlockId add(WorkBlock w);
        BlockId size() const;

        WorkBlock& at(const BlockId &id);
        const WorkBlock& at(const BlockId &id) const;

        std::vector<BlockId> conflictsOf(const BlockId &id) const;

        void move(const BlockId &id, TimeInterval interval);
        void remove(const BlockId &id);

        std::vector<BlockId> idsByStart() const;
        std::vector<BlockId> unfinishedAt(TimePoint now) const;

        std::chrono::seconds effectiveTimeOf(const BlockId &id, std::vector<TimeInterval> interruptions) const;

    private:

        std::map<BlockId, WorkBlock> m_calendar; 
        BlockId m_blockNextId = 0;
    
};

}