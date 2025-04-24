#ifndef READFILE_H
#define READFILE_H

#include <vector>
#include <string>
#include "task.h"

// Declare the function to read tasks from a file
std::vector<task> read_tasks_from_file(const std::string &filename);

#endif // READFILE_H