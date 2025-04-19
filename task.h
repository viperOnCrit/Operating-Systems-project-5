// filepath: /home/joey/intro to operting systems/projects/project 5/Operating-Systems-project-5/task.h
#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <string>
#include <sstream>
#include <vector>

struct task
{
    int id;
    int arrival_time; // time instance at which a task arrives
    int burst_time;   // CPU time requested by a task
};

task create_task(std::string line);
void print_task(const task &t);
void finish_task(int time, std::vector<task> &queue, int taskID);
void preform_active_task(int time, task &task);

#endif // TASK_H