#include <iostream>
#include <fstream>
#include <vector>
#include "task.h"
#include "readFile.h"
int atomictime = 5; // global variable to keep track of the current time

void preform_active_task(int time, task &task)
{
    std::cout << "<time " << time << "> proccess " << task.id << " is running" << std::endl;
    task.burst_time--;
}
void finish_task(int time, std::vector<task> &queue, int taskID){
    std::cout << "<time " << time << "> proccess " << queue[taskID].id << " is finished" << std::endl;
    queue.erase(queue.begin() + taskID);

}

void first_come_first_serve(std::vector<task> queue)
{
    int currentTime = 0;    // this is the current time (goes in values of 5, divide by 5 for printActiveTask)
    while (queue.size() > 1)
    {
        bool taskPreformed = false;
        for (int i = 0; i < queue.size(); i++) // check if any new tasks
        {
            task current_task = queue[i];
            while (current_task.arrival_time <= currentTime)
            {
                taskPreformed = true;
                preform_active_task(currentTime, queue[i]);
                if (queue[i].burst_time <= 0)
                {
                    currentTime++;
                    finish_task(currentTime, queue, i);
                    currentTime++;
                    break;
                }
                currentTime++;
            }
            if(taskPreformed){
                break;
            }
        }
        currentTime++; //wait
    }
}

int main()
{
    std::string inputFile = "task.list";

    std::string line;
    std::vector<task> tasks = read_tasks_from_file(inputFile); // Vector to store queue

    // start the scheduling algorithm

    // first come first serve
    first_come_first_serve(tasks);
    /* simple as, have each proccess get in  a queue when ready and pop the queue and let it run, repeat */

    // shortest remaining time first
    return 0;
}