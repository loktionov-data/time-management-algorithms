#ifndef TIMEMANAGER_TASK_H
#define TIMEMANAGER_TASK_H

#include <string>

// Task struct holds info about a task
struct Task {
    int duration;       // how long task takes
    int importance;     // task importance (1-5)
    std::string name;   // task name
};

#endif // TIMEMANAGER_TASK_H
