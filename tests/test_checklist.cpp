#undef NDEBUG  // assert must work in Release builds too
#include <cassert>
#include <iostream>
#include <stdexcept>

#include "truespan/Checklist.h"

using truespan::Checklist;

int main() {
    Checklist list;

    // A new checklist is empty and not complete
    assert(list.size() == 0);
    assert(list.doneCount() == 0);
    assert(!list.isComplete());

    // Adding items
    list.add("Read chapter 3");
    list.add("Solve two exercises");
    assert(list.size() == 2);
    assert(list.items()[0].text == "Read chapter 3");
    assert(list.items()[1].text == "Solve two exercises");
    assert(!list.items()[0].done);

    // Empty text is rejected and changes nothing
    bool rejected = false;
    try {
        list.add("");
    } catch (const std::invalid_argument &) {
        rejected = true;
    }
    assert(rejected);
    assert(list.size() == 2);

    // Marking items as done and back
    list.setDone(0, true);
    assert(list.items()[0].done);
    assert(list.doneCount() == 1);
    assert(!list.isComplete());
    list.setDone(1, true);
    assert(list.doneCount() == 2);
    assert(list.isComplete());
    list.setDone(0, false);
    assert(list.doneCount() == 1);
    assert(!list.isComplete());

    // An index past the end is rejected
    bool outOfRange = false;
    try {
        list.setDone(2, true);
    } catch (const std::out_of_range &) {
        outOfRange = true;
    }
    assert(outOfRange);

    std::cout << "All Checklist tests passed\n";
}
