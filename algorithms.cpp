#include <vector>
#include <iomanip>
#include <climits>
#include "task.h"
#include "readFile.h"

using namespace std;
int timeSlept = 0;
//Joey Katz
//algorithms.cpp
//copilot helped explain to me how RR works
//copilot spefically created limit_to_int (though thats only to stop warnings from the queue.size() function)
int limit_to_int(unsigned long value) {
    if (value > INT_MAX) {
        return INT_MAX; // Clamp to INT_MAX
    }
    return static_cast<int>(value); // Safe cast
}

bool contains(vector<task> queue, task t)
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

void stats_summary(vector<task> queue, int totalTime, int timeSlept)
{

    int totalWaitingTime = 0;
    int totalResponseTime = 0;
    int totalTurnaroundTime = 0;
    for (int i = 0; i < limit_to_int(queue.size()); i++)
    {
        totalWaitingTime += queue[i].waitingTime;
        totalResponseTime += queue[i].responseTime;
        totalTurnaroundTime += queue[i].turnaroundTime;
        /*         cout << queue[i].id<< ", Wait: " << queue[i].waitingTime
                    << ", Responce: " << queue[i].responseTime
                    <<", Turn: " << queue[i].turnaroundTime <<  endl; */
        // for debugging, remove later
    }
    cout << "========================================================================" << endl;
    cout << "Average Waiting Time:    " << fixed << setprecision(2) << (float)totalWaitingTime / limit_to_int(queue.size()) << endl;
    cout << "Average Response Time:   " << fixed << setprecision(2) << (float)totalResponseTime / limit_to_int(queue.size()) << endl;
    cout << "Average Turnaround Time: " << fixed << setprecision(2) << (float)totalTurnaroundTime / limit_to_int(queue.size()) << endl;
    cout << "CPU Utilization:         " << fixed << setprecision(2) << (float)(100.0 * (totalTime - timeSlept) / totalTime) << "%" << endl;
    cout << "========================================================================" << endl;
}

// updates the waiting time and response time of all tasks in the queue (except the one that is running)
void update_stats(vector<task> &queue, int taskID, int time)
{
    for (int i = 0; i < limit_to_int(queue.size()); i++)
    {
        if (queue[i].id != taskID)
        {
            if (queue[i].arrivalTime <= time)
            {
                queue[i].waitingTime++;
            }
        }
    }
}
// simulates the CPU waiting for a task to arrive
void wait_on_CPU(vector<task> &queue, int currentTime)
{
    cout << "<time " << currentTime << "> WAITED FOR TASK " << endl;
    update_stats(queue, 0, currentTime);
    timeSlept++;
}

void first_come_first_serve(vector<task> queue)
{
    vector<task> savedQueue; // used to save the finished tasks
    int currentTime = 0;     // this is the current time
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
            wait_on_CPU(queue, currentTime);
        }
        currentTime++; // pass time
    }
    cout << "<time " << currentTime << "> All processes finish ....." << endl;
    stats_summary(savedQueue, currentTime, timeSlept);
}

void shortest_time_remaining_first(std::vector<task> queue)
{
    vector<task> savedQueue; // used to save the finished tasks
    int currentTime = 0;     // this is the current time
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
            wait_on_CPU(queue, currentTime);
            currentTime++; // wait
        }
    }
    cout << "<time " << currentTime << "> All processes finish ....." << endl;
    stats_summary(savedQueue, currentTime, timeSlept);
}


void round_robin(std::vector<task> queue, int timeQuantum = 1)
{
    vector<task> savedQueue; // used to save the finished tasks
    if (timeQuantum <= 0)
    {
        cout << "Time quantum must be greater than 0" << endl;
        return;
    }
    vector<task> activeLoop;
    int currentTime = 0; // this is the current time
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