#include <iostream>
#include <vector>
#include <string>
#include "../src/task.h"
#include "../src/dp.h"
#include "test_utils.h"
#include "tests.h"

std::vector<Task> load_tasks(const std::string& filename);

// Test dynamic programming algorithm
void test_dp(const std::string& file) {
    int available_time = 8;

    std::vector<Task> tasks;
    try {
        tasks = load_tasks(file);
    } catch (const std::exception& e) {
        std::cerr << "Error loading tasks: " << e.what() << "\n";
        return;
    }

    auto result = dynamic_programming(tasks, available_time);

    print_result(result);
}
