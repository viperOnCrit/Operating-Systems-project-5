#include "stats.h"
#include "vectorHelper.h"
#include <iomanip>
#include <vector>

void shortest_time_remaining_first(std::vector<task> queue)
{
    std::vector<task> savedQueue; // used to save the finished tasks
    int currentTime = 0;     // this is the current time
    int timeSlept = 0;
    while (limit_to_int(queue.size()) > 0)
    {
        task shortestTask = create_task("0 0 99999999"); // if this task tries to run we know we didn't find a task
        int shortestTaskIndex = -1;
        for (int i = 0; i < limit_to_int(queue.size()); i++) // check if any new tasks
        {
            task currentTask = queue[i];
            if (currentTask.arrivalTime <= currentTime) // looking for the shortest task
            {
                if (currentTask.burstTime < shortestTask.burstTime)
                {                               // we know for certain that this is the shortest we currently checked
                    shortestTask = currentTask; // set the shortest task
                    shortestTaskIndex = i;
                }
                else if (currentTask.burstTime == shortestTask.burstTime)
                { // if we have a tie, we will pick the one that arrived first
                    if (currentTask.arrivalTime < shortestTask.arrivalTime)
                    {
                        shortestTask = currentTask;
                        shortestTaskIndex = i;
                    }
                }
            }
        }
        if (shortestTask.id != 0)
        { // found a task to run
            preform_active_task(currentTime, queue[shortestTaskIndex]);
            update_stats(queue, queue[shortestTaskIndex].id, currentTime);
            currentTime++;
            if (queue[shortestTaskIndex].burstTime <= 0)
            {
                finish_task(currentTime, queue, shortestTaskIndex, savedQueue);
            }
        }
        else
        {
            wait_on_CPU(queue, currentTime,timeSlept);
            currentTime++; // wait
        }
    }
    std::cout << "<time " << currentTime << "> All processes finish ....." << std::endl;
    stats_summary(savedQueue, currentTime, timeSlept);
}
