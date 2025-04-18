#include <vector>
#include "task.h"
#include "readFile.h"
using namespace std;
//FIXME: porcess 6 is not being printed
void first_come_first_serve(vector<task> queue)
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
    // do summary of tasks
}