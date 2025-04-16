#include "task.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;
task create_task(string line)
{
    task p;
    // split each line by space
    using namespace std;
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
    p.arrival_time = value[1];
    p.burst_time = value[2];
    return p;
}

void print_task(const task &t)
{
    cout << "Task ID: " << t.id
         << ", Arrival Time: " << t.arrival_time
         << ", Burst Time: " << t.burst_time
         << std::endl;
}