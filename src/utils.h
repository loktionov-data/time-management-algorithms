#ifndef TIMEMANAGER_UTILS_H
#define TIMEMANAGER_UTILS_H

#include <vector>
#include <string>
#include "task.h"

std::vector<Task> load_tasks(const std::string& filename);

#endif
