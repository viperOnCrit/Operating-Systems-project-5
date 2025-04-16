#ifndef READFILE_H
#define READFILE_H

#include <iostream>
#include <fstream>
#include <vector>
#include "task.h"


std::vector<task> read_tasks_from_file(const std::string &filename);


#endif