#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

struct task
{
    int id;
    int arrival_time; // time instance at which a task arrives
    int burst_time;   // CPU time requested by a task
};

task create_task(std::string line)
{
    task p;
    // split each line by space
    using namespace std;
    istringstream iss(line); // Use the input line to initialize the stringstream
    string s;
    int i = 0;
    int value[3];
    while (std::getline(iss, s, ' '))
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
    std::cout << "Task ID: " << t.id
              << ", Arrival Time: " << t.arrival_time
              << ", Burst Time: " << t.burst_time
              << std::endl;
}

int main()
{
    std::ifstream inputFile("task.list"); // Open the file for reading
    if (!inputFile)
    {
        std::cerr << "Error: Could not open the file!" << std::endl;
        return 1; // Exit with an error code
    }

    std::string line;
    while (std::getline(inputFile, line))
    { // Read the file line by line
        print_task(create_task(line));
    }
    inputFile.close(); // Close the file

    // start the scheduling algorithm

    /*
    basic idea, make each task a thread, have have them all properlly start once the simulation starts
    have them run in parallel, announcing that they want to start (with proper brust time)
    the burst time is done with a sleep command

    */

    // first come first serve
    /* simple as, have each proccess get in  a queue when ready and pop the queue and let it run, repeat */

    // round robin

    // shortest remaining time first
    return 0;
}