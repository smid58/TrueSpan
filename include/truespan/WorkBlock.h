#pragma once

#include <string>

#include "truespan/TimeInterval.h"
#include "truespan/Checklist.h"

namespace truespan
{

class WorkBlock
{
    public:

        WorkBlock(const std::string &title, TimeInterval interval);
        
        const std::string &title() const;
        TimeInterval interval() const;

        Checklist &checklist();
        const Checklist &checklist() const;

        bool collidesWith(const WorkBlock &other) const;

        void moveTo(TimeInterval interval);

    private:
        std::string m_Title;
        TimeInterval m_Interval;
        Checklist m_Checklist;

};

}   