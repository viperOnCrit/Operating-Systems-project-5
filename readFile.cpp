#include <iostream>
#include <fstream>
#include <vector>
#include <task.h>
#include <task.cpp>

using namespace std;



vector<task> read_tasks_from_file(const string &filename)
{
    ifstream inputFile("task.list"); // Open the file for reading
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
        print_task(test);      // Print the task TO BE REMOVED
        queue.push_back(test); // Add the task to the vector
    }
    inputFile.close(); // Close the file
}