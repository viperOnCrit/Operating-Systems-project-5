#include "task.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;
//Joey Katz
//task.cpp


// Function to create a task from a string line
// The line should be in the format "id arrivalTime burstTime"
// Example: "1 0 5" means task with ID 1, arrival time 0, and burst time 5
task create_task(string line)
{
    task p;
    // split each line by space
    istringstream iss(line); // Use the input line to initialize the stringstream
    string s;
    int i = 0;
    int value[3];
    while (getline(iss, s, ' '))
    {                       // Use iss as the input stream
        value[i] = stoi(s); // Convert the string to an integer
        i++;
    }
    p.id = value[0];
    p.arrivalTime = value[1];
    p.burstTime = value[2];
    p.responseTime = 0;   // Initialize response time
    p.waitingTime = 0;    // Initialize waiting time
    p.turnaroundTime = 0; // Initialize turnaround time
    p.started = false;    // Initialize started flag
    return p;
}

void print_task(const task &t)
{
    cout << "Task ID: " << t.id
         << ", Arrival Time: " << t.arrivalTime
         << ", Burst Time: " << t.burstTime
         << std::endl;
}

void finish_task(int time, vector<task> &queue, int taskID, vector<task> &savedQueue)

{
    // update the turnaround time, waiting time, and response time

    cout << "<time " << time << "> process " << queue[taskID].id << " is finished..." << endl; // print out the finish message
    int test = queue[taskID].arrivalTime;
    queue[taskID].turnaroundTime = time - queue[taskID].arrivalTime; // update the turnaround time
    savedQueue.push_back(queue[taskID]);
    queue.erase(queue.begin() + taskID); // remove from active queue
}

void preform_active_task(int time, task &task)
{

    cout << "<time " << time << "> process " << task.id << " is running" << endl;
    if (!task.started)
    {
        task.responseTime = time - task.arrivalTime; // update the response time
        task.started = true;                         // set the task as started
    }
    task.burstTime--;
}