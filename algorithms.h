#include <vector>
#include <iomanip>
#include "task.h"

void first_come_first_serve(std::vector<task> queue);
void shortest_time_remaining_first(std::vector<task> queue);
void round_robin(std::vector<task> queue, int timeQuantum = 1);