// filepath: /home/joey/intro to operting systems/projects/project 5/Operating-Systems-project-5/task.h
#ifndef TASK_H
#define TASK_H

#include "task.h"
#include <iostream>
#include <string>
#include <sstream>

struct task
{
    int id;
    int arrival_time; // time instance at which a task arrives
    int burst_time;   // CPU time requested by a task
};

#endif // TASK_H