#include "stats.h"
#include "vectorHelper.h"
#include <iomanip>
#include <vector>


void first_come_first_serve(std::vector<task> queue)
{
    std::vector<task> savedQueue; // used to save the finished tasks
    int currentTime = 0;     // this is the current time
    int timeSlept = 0;
    while (limit_to_int(queue.size()) > 0)
    {
        bool taskPreformed = false;
        for (int i = 0; i < limit_to_int(queue.size()); i++) // check if any new tasks
        {
            task currentTask = queue[i];
            while (currentTask.arrivalTime <= currentTime)
            {
                taskPreformed = true;
                preform_active_task(currentTime, queue[i]);
                update_stats(queue, queue[i].id, currentTime);
                currentTime++;
                if (queue[i].burstTime <= 0)
                {
                    finish_task(currentTime, queue, i, savedQueue);
                    currentTime--;
                    break;
                }
            }
            if (taskPreformed)
            {
                break;
            }
        }
        if (!taskPreformed)
        {
            wait_on_CPU(queue, currentTime,timeSlept);
        }
        currentTime++; // pass time
    }
    std::cout << "<time " << currentTime << "> All processes finish ....." << std::endl;
    stats_summary(savedQueue, currentTime, timeSlept);
}