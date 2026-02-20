#include "test_utils.h"
#include "../src/task.h"
#include <iostream>

// Print tasks nicely
void print_result(const std::vector<Task>& tasks) {
    for (const auto& t : tasks) {
        std::cout << "- " << t.name
                  << " (time=" << t.duration
                  << ", importance=" << t.importance << ")\n";
    }
}
