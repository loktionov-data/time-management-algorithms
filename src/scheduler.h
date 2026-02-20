#ifndef TIMEMANAGER_SCHEDULER_H
#define TIMEMANAGER_SCHEDULER_H

#include <vector>
#include "task.h"
#include "greedy.h"
#include "dp.h"


class Scheduler {
public:
    // Constructor
    Scheduler() = default;

    // Greedy algorithm
    std::vector<Task> solveGreedy(std::vector<Task>& tasks, int available_time) {
        return greedy(tasks, available_time);
    }

    // Dynamic programming algorithm
    std::vector<Task> solveDP(std::vector<Task>& tasks, int available_time) {
        return dynamic_programming(tasks, available_time);
    }
};

#endif // TIMEMANAGER_SCHEDULER_H
