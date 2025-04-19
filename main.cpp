#include <iostream>
#include <fstream>
#include <vector>
#include <termios.h>
#include <unistd.h>
#include "readFile.h"
#include "algorithms.h"
using namespace std;
int atomictime = 5; // global variable to keep track of the current time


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
    cout<< "========================================================================" << endl;
    // shortest remaining time first
    cout << "Starting shortest remaining time first, press any key to start..." << endl;
    wait_for_keypress(); // Wait for any key press again
    cout<< "========================================================================" << endl;
    shortest_time_remaining_first(tasks);
    // round robin
    return 0;
}