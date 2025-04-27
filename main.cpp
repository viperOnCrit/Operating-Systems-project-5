#include <iostream>
#include <fstream>
#include <vector>
#include <unistd.h>
#include "readFile.h"
#include "algorithms.h"
using namespace std;

int main()
{
    cout << "please input a file name: ";
    string inputFile;
    cin >> inputFile;
    vector<task> tasks = read_tasks_from_file(inputFile); // Vector to store queue
    cout << "There are " << tasks.size() << " tasks loaded from \"" << inputFile << "\"." << endl;

    // start the scheduling algorithm
    cout << "please input mode [FCFS|RR|SRTF]: ";
    string mode;
    cin >> mode;
    if (mode == "FCFS" || mode == "fcfs") // first come first serve
    {
        cout << "Starting First Come First Serve..." << endl;
        sleep(1); // make sure the user sees the message
        cout << "========================================================================" << endl;
        first_come_first_serve(tasks);
    }

    else if (mode == "SRTF" || mode == "srtf")
    {
        cout << "Starting shortest remaining time first..." << endl;
        sleep(1); // make sure the user sees the message
        cout << "========================================================================" << endl;
        shortest_time_remaining_first(tasks);
    }
    else if (mode == "RR" || mode == "rr")
    {

        cout << "please input time quantum: ";
        int timeQuantum;
        cin >> timeQuantum;
        cout << "Starting Round Robin with time quantum of " << timeQuantum << "..." << endl;
        cout << "========================================================================" << endl;
        sleep(1); // make sure the user sees the message
        round_robin(tasks, timeQuantum);
    }
    else
    {
        cout << "Invalid mode, closing..." << endl;
    }
    return 0;
}