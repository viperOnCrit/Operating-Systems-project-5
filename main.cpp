#include <iostream>
#include <fstream>
#include <vector>
#include "task.h"
#include "readFile.h"



struct task
{
    int id;
    int arrival_time; // time instance at which a task arrives
    int burst_time;   // CPU time requested by a task
};



int main()
{
    std::string inputFile = "task.list";

    std::string line;
    std::vector<task> queue = read_tasks_from_file(inputFile); // Vector to store queue

    // start the scheduling algorithm


    // first come first serve
    /* simple as, have each proccess get in  a queue when ready and pop the queue and let it run, repeat */

    // round robin

    // shortest remaining time first
    return 0;
}