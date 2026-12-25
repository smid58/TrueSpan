#pragma once 

#include <string>
#include <vector>

namespace truespan
{

struct ChecklistItem
{
    bool done = false;
    std::string text;
};



class Checklist{

    public: 
        
        void add(const std::string &text);
        void setDone(const size_t &index, const bool &b);
        size_t doneCount() const;
        size_t size() const;
        bool isComplete() const;
        const std::vector<ChecklistItem> &items() const;
        

    private:
        std::vector<ChecklistItem> m_Items;

};

}