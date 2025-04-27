#include "readFile.h"
#include "task.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
//Joey Katz
//readFile.cpp
//copilot helped explain to me how to read a file in c++

using namespace std;

vector<task> read_tasks_from_file(const string &filename)
{
    ifstream inputFile(filename); // Open the file for reading
    if (!inputFile)
    {
        cerr << "Error: Could not open the file!" << std::endl;
        return {}; // Return an empty vector to indicate failure
    }

    string line;
    vector<task> queue; // Vector to store queue
    while (getline(inputFile, line))
    { // Read the file line by line
        task test = create_task(line);
        queue.push_back(test); // Add the task to the vector
    }
    inputFile.close(); // Close the file
    return queue;      // Return the vector of tasks
}