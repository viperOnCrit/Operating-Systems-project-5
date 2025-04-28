#include <vector>
#include <iomanip>
#include "task.h"

void stats_summary(std::vector<task> queue, int totalTime, int timeSlept);
void update_stats(std::vector<task> &queue, int taskID, int time);
void wait_on_CPU(std::vector<task> &queue, int currentTime, int &timeSlept);