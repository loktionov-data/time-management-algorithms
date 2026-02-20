#include <vector>
#include "task.h"

// Greedy algorithm: pick tasks by efficiency (importance / duration)
std::vector<Task> greedy(std::vector<Task> &tasks, int available_time) {

    // Bubble sort tasks by efficiency
    for (int i = 0; i < tasks.size()-1; i++) {
        for (int j = 0; j < tasks.size()-i-1; j++) {
            float efficiency1 = float(tasks[j].importance) / float(tasks[j].duration);
            float efficiency2 = float(tasks[j+1].importance) / float(tasks[j+1].duration);
            if (efficiency2 > efficiency1) {
                std::swap(tasks[j], tasks[j+1]); // swap tasks
            }
        }
    }

    int time = available_time;
    std::vector<Task> greedy_tasks;

    // select tasks while there is time
    for (auto &t: tasks) {
        if (time == 0) break;
        if (time >= t.duration) {
            greedy_tasks.push_back(t);
            time -= t.duration;
        }
    }

    return greedy_tasks;
}
