#include "utils.h"
#include <fstream>
#include <stdexcept>

// Load tasks from a file
std::vector<Task> load_tasks(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot open input file");
    }

    std::vector<Task> tasks;
    Task t;

    // read tasks: name duration importance
    while (file >> t.name >> t.duration >> t.importance) {
        tasks.push_back(t);
    }

    return tasks;
}
