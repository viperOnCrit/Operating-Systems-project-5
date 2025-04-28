#include <vector>
#include <iomanip>
#include "task.h"
#include "vectorHelper.h"

using namespace std;

//Joey Katz
//algorithms.cpp
//copilot helped explain to me how RR works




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
void wait_on_CPU(vector<task> &queue, int currentTime, int &timeSlept)
{
    cout << "<time " << currentTime << "> WAITED FOR TASK " << endl;
    update_stats(queue, 0, currentTime);
    timeSlept++;
}





