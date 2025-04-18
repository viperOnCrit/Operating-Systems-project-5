#include <iostream>
#include <fstream>
#include <vector>
#include <termios.h>
#include <unistd.h>
#include "task.h"
#include "readFile.h"
using namespace std;
int atomictime = 5; // global variable to keep track of the current time

void preform_active_task(int time, task &task)
{
    cout << "<time " << time << "> proccess " << task.id << " is running" << endl;
    task.burst_time--;
}
void finish_task(int time, vector<task> &queue, int taskID){
    cout << "<time " << time << "> proccess " << queue[taskID].id << " is finished..." << endl;
    queue.erase(queue.begin() + taskID);

}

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
}

// Function to wait for any key press
void wait_for_keypress() {
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt); // Get current terminal settings
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // Apply new settings
    getchar(); // Wait for a key press
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Restore old settings
}

int main()
{
    string inputFile = "task.list";

    string line;
    vector<task> tasks = read_tasks_from_file(inputFile); // Vector to store queue
    cout << "There are "<< tasks.size() <<" tasks loaded from \"" << inputFile << "\". Press any key to continue ...  " << endl;
    wait_for_keypress(); // Wait for any key press
    
    // start the scheduling algorithm

    // first come first serve
    cout << "Starting First Come First Serve, press any key to start..." << endl;
    wait_for_keypress(); // Wait for any key press again
    cout<< "========================================================================" << endl;
    first_come_first_serve(tasks);
    /* simple as, have each proccess get in  a queue when ready and pop the queue and let it run, repeat */

    // shortest remaining time first
    return 0;
}