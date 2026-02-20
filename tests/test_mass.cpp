#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include "../src/task.h"
#include "../src/scheduler.h"
#include "../src/utils.h"
#include "tests.h"

std::vector<Task> load_tasks(const std::string& filename);

// Run multiple generated test files
void test_mass_generated(Scheduler scheduler) {
    // List of test files
    std::vector<std::string> files = {
        "data/test1.txt", "data/test2.txt", "data/test3.txt",
        "data/test4.txt", "data/test5.txt", "data/test6.txt",
        "data/test7.txt"
    };

    int available_time = 16;

    for (const auto& f : files) {
        std::vector<Task> tasks;
        try {
            tasks = load_tasks(f);
        } catch (const std::exception& e) {
            std::cerr << "Error loading " << f << ": " << e.what() << "\n";
            continue;
        }

        std::cout << "\n=== Running on " << f << " ===\n";

        // measure Greedy
        auto start_g = std::chrono::high_resolution_clock::now();
        auto greedy_result = scheduler.solveGreedy(tasks, available_time);
        auto end_g = std::chrono::high_resolution_clock::now();

        // measure DP
        auto start_dp = std::chrono::high_resolution_clock::now();
        auto dp_result = scheduler.solveDP(tasks, available_time);
        auto end_dp = std::chrono::high_resolution_clock::now();

        // calculate total importance
        int greedy_importance = 0;
        for (auto &t : greedy_result) greedy_importance += t.importance;

        int dp_importance = 0;
        for (auto &t : dp_result) dp_importance += t.importance;

        // calculate time in ms
        auto greedy_ms = std::chrono::duration_cast<std::chrono::microseconds>(end_g - start_g).count() / 1000.0;
        auto dp_ms = std::chrono::duration_cast<std::chrono::microseconds>(end_dp - start_dp).count() / 1000.0;

        // print results
        std::cout << "Total tasks in file: " << tasks.size() << "\n";
        std::cout << "Greedy: Importance=" << greedy_importance
                  << ", Tasks selected by Greedy: " << greedy_result.size()
                  << ", Time=" << greedy_ms << " ms\n";

        std::cout << "DP: Importance=" << dp_importance
                  << ", Tasks selected by DP: " << dp_result.size()
                  << ", Time=" << dp_ms << " ms\n";
    }
}
