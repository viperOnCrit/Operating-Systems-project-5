#include <vector>
#include "task.h"
#include "readFile.h"
#include <algorithm> // Required for std::find
using namespace std;

bool contains(vector<task> queue, task t)
{
    for (int i = 0; i < queue.size(); i++)
    {
        if (queue[i].id == t.id)
        {
            return false;
        }
    }
    return true;
}

void first_come_first_serve(vector<task> queue)
{
    int currentTime = 0; // this is the current time 
    while (queue.size() > 0)
    {
        bool taskPreformed = false;
        for (int i = 0; i < queue.size(); i++) // check if any new tasks
        {
            task currentTask = queue[i];
            while (currentTask.arrival_time <= currentTime)
            {
                taskPreformed = true;
                preform_active_task(currentTime, queue[i]);
                if (queue[i].burst_time <= 0)
                {
                    currentTime++;
                    finish_task(currentTime, queue, i);
                    break;
                }
                currentTime++;
            }
            if (taskPreformed)
            {
                break;
            }
        }
        currentTime++; // wait
    }
    cout << "<time " << currentTime << "> All processes finish ......" << endl;
    // TODO: summary of tasks
}

void shortest_time_remaining_first(std::vector<task> queue)
{
    int currentTime = 0; // this is the current time 
    while (queue.size() > 0)
    {
        task shortestTask = create_task("0 0 99999999");
        int shortestTaskIndex = -1;
        bool taskPreformed = false;
        for (int i = 0; i < queue.size(); i++) // check if any new tasks
        {
            task currentTask = queue[i];
            if (currentTask.arrival_time <= currentTime && currentTask.burst_time < shortestTask.burst_time) // looking for the shortest task
            {
                shortestTask = currentTask;
                shortestTaskIndex = i;
            }
        }
        if (shortestTask.id != 0)
        { // found a task to run
            taskPreformed = true;
            preform_active_task(currentTime, queue[shortestTaskIndex]);
            currentTime++;
            if (queue[shortestTaskIndex].burst_time <= 0)
            {
                finish_task(currentTime, queue, shortestTaskIndex);
            }
        }
        else
        {
            cout << "<time " << currentTime << "> WAITED FOR TASK " << endl;
            currentTime++; // wait
        }
    }
    cout << "<time " << currentTime << "> All processes finish ......" << endl;
    // TODO: do summary of tasks
}

void round_robin(std::vector<task> queue){ //NOT FINISHED
    vector<int> doneForLoopTasks;
    int currentTime = 0; // this is the current time 
    bool taskPreformed = false;
    while (queue.size() > 0)
    {

    }
    cout << "<time " << currentTime << "> All processes finish ......" << endl;
    // TODO: summary of tasks


}