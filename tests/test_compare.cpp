#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>

#include "../src/task.h"
#include "../src/greedy.h"
#include "../src/dp.h"
#include "test_utils.h"
#include "tests.h"
#include "../src/utils.h"

std::vector<Task> load_tasks(const std::string& filename);

// Compare greedy and dp multiple times
void test_compare(const std::string& file) {
    int available_time = 8;
    const int runs = 1000;

    std::vector<Task> tasks;
    try {
        tasks = load_tasks(file);
    } catch (const std::exception& e) {
        std::cerr << "Error loading tasks: " << e.what() << "\n";
        return;
    }

    using clock = std::chrono::high_resolution_clock;

    //GREEDY
    long long greedy_total_us = 0;
    std::vector<Task> greedy_result;

    for (int i = 0; i < runs; ++i) {
        auto start = clock::now();
        greedy_result = greedy(tasks, available_time);
        auto end = clock::now();

        greedy_total_us +=
            std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    }

    double greedy_avg_ms =
        static_cast<double>(greedy_total_us) / runs / 1000.0;

    std::cout << "Greedy result:\n";
    print_result(greedy_result);
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Average execution time: "
              << greedy_avg_ms << " ms\n";

    //DYNAMIC PROGRAMMING
    long long dp_total_us = 0;
    std::vector<Task> dp_result;

    for (int i = 0; i < runs; ++i) {
        auto start = clock::now();
        dp_result = dynamic_programming(tasks, available_time);
        auto end = clock::now();

        dp_total_us +=
            std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    }

    double dp_avg_ms =
        static_cast<double>(dp_total_us) / runs / 1000.0;

    std::cout << "Dynamic programming result:\n";
    print_result(dp_result);
    std::cout << "Average execution time: "
              << dp_avg_ms << " ms\n\n";
}
