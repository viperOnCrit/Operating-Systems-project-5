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
    int arrivalTime;    // when a task arrives
    int burstTime;      // CPU time requested by a task
    int responseTime;   // time taken for intial response
    int waitingTime;    // time spent waiting for CPU after intial response
    int turnaroundTime; // time taken to finish the task
    bool started;       // if the task has started
};

task create_task(std::string line);
void print_task(const task &t);
void finish_task(int time, std::vector<task> &queue, int taskID, std::vector<task> &savedQueue);
void preform_active_task(int time, task &task);

#endif // TASK_H