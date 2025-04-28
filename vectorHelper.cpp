#include <climits>
#include <vector>
#include "task.h"
//Joey Katz
//vectorHelper.cpp
//copilot spefically created limit_to_int (though thats only to stop warnings from the queue.size() function)
int limit_to_int(unsigned long value) {
    if (value > INT_MAX) {
        return INT_MAX; // Clamp to INT_MAX
    }
    return static_cast<int>(value); // Safe cast
}

bool contains(std::vector<task> queue, task t)
{
    for (int i = 0; i < limit_to_int(queue.size()); i++)
    {
        if (queue[i].id == t.id)
        {
            return false;
        }
    }
    return true;
}
