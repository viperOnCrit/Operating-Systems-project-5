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
                currentTime++;
                if (queue[i].burst_time <= 0)
                {
                    finish_task(currentTime, queue, i);
                    currentTime--;
                    break;
                }
            }
            if (taskPreformed)
            {
                break;
            }
        }
        currentTime++; // wait
    }
    cout << "<time " << currentTime << "> All processes finish ....." << endl;
    // TODO: summary of tasks
}

void shortest_time_remaining_first(std::vector<task> queue)
{
    int currentTime = 0; // this is the current time
    while (queue.size() > 0)
    {
        task shortestTask = create_task("0 0 99999999"); // if this task tries to run we know we didn't find a task
        int shortestTaskIndex = -1;
        bool taskPreformed = false;
        for (int i = 0; i < queue.size(); i++) // check if any new tasks
        {
            task currentTask = queue[i];
            if (currentTask.arrival_time <= currentTime) // looking for the shortest task
            {
                if (currentTask.burst_time < shortestTask.burst_time)
                {                               // we know for certain that this is the shortest we currently checked
                    shortestTask = currentTask; // set the shortest task
                    shortestTaskIndex = i;
                }
                else if (currentTask.burst_time == shortestTask.burst_time)
                { // if we have a tie, we will pick the one that arrived first
                    if (currentTask.arrival_time < shortestTask.arrival_time)
                    {
                        shortestTask = currentTask;
                        shortestTaskIndex = i;
                    }
                }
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
    cout << "<time " << currentTime << "> All processes finish ....." << endl;
    // TODO: do summary of tasks
}

void check_for_new_tasks(std::vector<task> &queue, int currentTime, std::vector<task> &activeLoop)
{
    for (int i = 0; i < queue.size(); i++) // check if any new tasks
    {
        task currentTask = queue[i];
        if (queue[i].arrival_time <= currentTime)
        {
            activeLoop.push_back(queue[i]);
            queue.erase(queue.begin() + i);
            i--;
        }
    }
}

void round_robin(std::vector<task> queue, int timeQuantum = 1)
{ // NOT FINISHED
    if (timeQuantum <= 0)
    {
        cout << "Time quantum must be greater than 0" << endl;
        return;
    }
    vector<task> activeLoop;
    int currentTime = 0; // this is the current time
    bool taskPreformed = false;
    do
    {
        check_for_new_tasks(queue, currentTime, activeLoop);
        if (activeLoop.size() > 0) // make sure there is a task to run
        {
            task currentTask = activeLoop[0];
            for (int i = 0; i < timeQuantum; i++)
            {
                preform_active_task(currentTime, currentTask);
                currentTime++;
                check_for_new_tasks(queue, currentTime, activeLoop);
                if (currentTask.burst_time <= 0)
                {
                    break;
                }
            }
            if (currentTask.burst_time <= 0)
            { // removed if finished
                finish_task(currentTime, activeLoop, 0);
                activeLoop.erase(activeLoop.begin());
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
            currentTime++; // wait
        }
    } while (queue.size() > 0 || activeLoop.size() > 0);
    cout << "<time " << currentTime << "> All processes finish ......" << endl;
    // TODO: summary of tasks
}