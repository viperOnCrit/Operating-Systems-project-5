#include <vector>
#include <iomanip>
#include "task.h"
#include "vectorHelper.h"
#include "stats.h"
using namespace std; // pure convience

void check_for_new_tasks(std::vector<task> &queue, int currentTime, std::vector<task> &activeLoop)
{
    for (int i = 0; i < limit_to_int(queue.size()); i++) // check if any new tasks
    {
        if (queue[i].arrivalTime <= currentTime)
        {
            activeLoop.push_back(queue[i]);
            queue.erase(queue.begin() + i);
            i--;
        }
    }
}

void round_robin(std::vector<task> queue, int timeQuantum = 1)
{

    if (timeQuantum <= 0)
    {
        cout << "Time quantum must be greater than 0" << endl;
        return;
    }
    vector<task> savedQueue; // used to save the finished tasks
    vector<task> activeLoop;
    int currentTime = 0; // this is the current time
    int timeSlept = 0;
    do
    {
        check_for_new_tasks(queue, currentTime, activeLoop);
        if (activeLoop.size() > 0) // make sure there is a task to run
        {
            task currentTask = activeLoop[0];
            for (int i = 0; i < timeQuantum; i++)
            {
                check_for_new_tasks(queue, currentTime, activeLoop);
                preform_active_task(currentTime, currentTask);
                update_stats(activeLoop, currentTask.id, currentTime);
                currentTime++;

                if (currentTask.burstTime <= 0)
                {
                    break;
                }
            }
            if (currentTask.burstTime <= 0)
            { // removed if finished
                activeLoop[0] = currentTask;
                finish_task(currentTime, activeLoop, 0, savedQueue);
            }
            else
            { // but to back of loop if not finished
                activeLoop.push_back(currentTask);
                activeLoop.erase(activeLoop.begin());
            }
            check_for_new_tasks(queue, currentTime, activeLoop);
        }
        else
        {
            cout << "<time " << currentTime << "> WAITED FOR TASK " << endl;
            timeSlept++;
            currentTime++; // wait
        }
    } while (limit_to_int(queue.size()) > 0 || activeLoop.size() > 0);
    cout << "<time " << currentTime << "> All processes finish ......" << endl;
    stats_summary(savedQueue, currentTime, timeSlept);
}