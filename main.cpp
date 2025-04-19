#include <iostream>
#include <fstream>
#include <vector>
#include <unistd.h>
#include "readFile.h"
#include "algorithms.h"
using namespace std;
int atomictime = 5; // global variable to keep track of the current time



int main()
{
    string inputFile = "task.list";
    string line;
    vector<task> tasks = read_tasks_from_file(inputFile); // Vector to store queue
    cout << "There are "<< tasks.size() <<" tasks loaded from \"" << inputFile << "\"." << endl;
    
    // start the scheduling algorithm
    cout << "please input mode [FCFS|RR|SRTF] (default: FCFS): ";
    string mode;
    cin >> mode;
    if (mode == "FCFS" || mode == "fcfs") //first come first serve
    {
        cout << "Starting First Come First Serve..." << endl;
        sleep(1); // Sleep for a bit to make sure the user sees the message
        cout<< "========================================================================" << endl;
        first_come_first_serve(tasks);
    }
    else if (mode == "RR" || mode == "rr")
    {
        cout << "Starting Round Robin..." << endl;
        cout << "NOT IMPLEMENTED YET" << endl;
        //round_robin(tasks);
    }
    else if (mode == "SRTF" || mode == "srtf")
    {
        cout << "Starting shortest remaining time first.." << endl;
        sleep(1); // Sleep for a bit to make sure the user sees the message
        cout<< "========================================================================" << endl;
        shortest_time_remaining_first(tasks);
    }
    else
    {
        cout << "Invalid mode, closing..." << endl;
    }
    return 0;
}