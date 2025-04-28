#include <iostream>
#include <fstream>
#include <vector>
#include <unistd.h>
#include "readFile.h"
#include "RR.h"
#include "STRF.h"
#include "FCFS.h"
using namespace std;
// Joey Katz
// main.cpp
// copilot helped with giving me a starting point for main.cpp and explained to me how to do basic c++ stuff since its been awhile since I have done c++

int main(int argc, char *argv[])
{
    // check if the user has provided a file name
    if (argc < 3)
    {
        cout << "please provide a file name and algorithm as an argument (format is [taskFile [FCFS|RR|SRTF] [time_quantum]])" << endl;
        return 1;
    }
    // read the tasks from the file
    string fileName = argv[1];
    cout << "Reading tasks from file: " << fileName << endl;
    vector<task> tasks = read_tasks_from_file(fileName); // Vector to store queue
    if (tasks.empty())                                   // make sure the file was read correctly
    {
        cout << "Error: No tasks found in the file!" << endl;
        return 1; // Exit if no tasks are found
    }
    cout << "There are " << tasks.size() << " tasks loaded from \"" << fileName << "\"." << endl;

    // start the scheduling algorithm

    string mode = argv[2];                // get the mode from the command line argument
    if (mode == "FCFS" || mode == "fcfs") // first come first serve
    {
        cout << "Starting First Come First Serve..." << endl;
        sleep(1); // make sure the user sees the message
        cout << "========================================================================" << endl;
        first_come_first_serve(tasks);
    }
    else if (mode == "SRTF" || mode == "srtf") // shortest time remaining first
    {
        cout << "Starting shortest remaining time first..." << endl;
        sleep(1); // make sure the user sees the message
        cout << "========================================================================" << endl;
        shortest_time_remaining_first(tasks);
    }
    else if (mode == "RR" || mode == "rr") //round robin
    {
        if (argc < 4)
        {
            cout << "please provide a time quantum as an argument" << endl;
            return 1;
        }
        cout << "please input time quantum: ";
        int timeQuantum = std::stoi(argv[3]);
        cout << "Starting Round Robin with time quantum of " << timeQuantum << "..." << endl;
        sleep(1); // make sure the user sees the message
        cout << "========================================================================" << endl;
        round_robin(tasks, timeQuantum);
    }
    else
    {
        cout << "Invalid mode, closing... (format is [taskFile [FCFS|RR|SRTF] [time_quantum]])" << endl;
    }
    return 0;
}