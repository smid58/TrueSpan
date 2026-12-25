#include "truespan/Checklist.h"

#include <stdexcept>

namespace truespan
{
    void Checklist::add(const std::string &text)
    {
        if (text.empty()) {throw std::invalid_argument("Add text to Item");}
        m_Items.push_back({false, text});
    }

    void Checklist::setDone(const size_t &index, const bool &done)
    {
        if (index >= m_Items.size()) {throw std::out_of_range("Item doesn't exist");}

        m_Items[index].done = done;
    }   

    size_t Checklist::doneCount() const
    {
        size_t cnt = 0;

        for (const ChecklistItem &item : m_Items)
        {
            if (item.done) {cnt++;}
        }

        return cnt;
    }

    size_t Checklist::size() const {return m_Items.size();}

    bool Checklist::isComplete() const
    {
        return !m_Items.empty() && (size() == doneCount());
    }

    const std::vector<ChecklistItem> & Checklist::items() const
    {
        return m_Items;
    }

}