#ifndef TIMEMANAGER_DP_H
#define TIMEMANAGER_DP_H
#include <vector>
#include "task.h"

std::vector<Task> dynamic_programming(std::vector<Task> &tasks, int available_time);

#endif