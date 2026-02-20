#include <iostream>
#include <vector>
#include <string>
#include <chrono>

#include "task.h"
#include "scheduler.h"
#include "utils.h"
#include "../tests/tests.h"

// Print simple usage help
void print_help() {
    std::cout << "Usage:\n";
    std::cout << "  --algo greedy|dp|test_greedy|test_dp|test_compare\n";
    std::cout << "  --compare\n";
    std::cout << "  --time <available_time>\n";
    std::cout << "  --input <file>\n";
    std::cout << "  --help\n";
}

int main(int argc, char* argv[]) {
    std::string algo;
    std::string input_file;
    int available_time = -1;
    bool compare = false;

    // PARSE ARGUMENTS
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "--help") {
            print_help();
            return 0;
        } else if (arg == "--algo" && i + 1 < argc) {
            algo = argv[++i];
        } else if (arg == "--time" && i + 1 < argc) {
            available_time = std::stoi(argv[++i]);
        } else if (arg == "--input" && i + 1 < argc) {
            input_file = argv[++i];
        } else if (arg == "--compare") {
            compare = true;
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            return 1;
        }
    }

    Scheduler scheduler;

    //TEST MODES
    if (algo == "test_greedy") {
        test_greedy("data/small.txt");
        test_greedy("data/medium.txt");
        test_greedy("data/large.txt");
        return 0;
    } else if (algo == "test_dp") {
        test_dp("data/small.txt");
        test_dp("data/medium.txt");
        test_dp("data/large.txt");
        return 0;
    } else if (algo == "test_compare") {
        test_compare("data/small.txt");
        test_compare("data/medium.txt");
        test_compare("data/large.txt");
        return 0;
    }
    else if (algo == "test_mass") {
        test_mass_generated(scheduler);
        return 1;
    }


    //SINGLE ALGORITHM MODE
    if (input_file.empty() || available_time < 0) {
        print_help();
        return 1;
    }

    std::vector<Task> tasks;
    try {
        tasks = load_tasks(input_file);
    } catch (const std::exception& e) {
        std::cerr << "Error loading tasks: " << e.what() << "\n";
        return 1;
    }

    using clock = std::chrono::high_resolution_clock;

    //COMPARE MODE
    if (compare) {
        auto start_g = clock::now();
        auto greedy_result = scheduler.solveGreedy(tasks, available_time);
        auto end_g = clock::now();

        auto start_dp = clock::now();
        auto dp_result = scheduler.solveDP(tasks, available_time);
        auto end_dp = clock::now();

        int greedy_importance = 0;
        for (const auto& t : greedy_result) greedy_importance += t.importance;

        int dp_importance = 0;
        for (const auto& t : dp_result) dp_importance += t.importance;

        auto greedy_time_us = std::chrono::duration_cast<std::chrono::microseconds>(end_g - start_g).count();
        auto dp_time_us = std::chrono::duration_cast<std::chrono::microseconds>(end_dp - start_dp).count();

        std::cout << "Greedy:\n  Importance: " << greedy_importance
                  << "\n  Time: " << greedy_time_us / 1000.0 << " ms\n\n";

        std::cout << "Dynamic programming:\n  Importance: " << dp_importance
                  << "\n  Time: " << dp_time_us / 1000.0 << " ms\n";

        return 0;
    }

    //SINGLE ALGORITHM EXECUTION
    std::vector<Task> result;
    auto start = clock::now();

    if (algo == "greedy") {
        result = scheduler.solveGreedy(tasks, available_time);
    } else if (algo == "dp") {
        result = scheduler.solveDP(tasks, available_time);
    } else {
        std::cerr << "Unknown algorithm: " << algo << "\n";
        return 1;
    }

    auto end = clock::now();
    auto time_us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    int total_time = 0;
    int total_importance = 0;

    std::cout << "Chosen tasks:\n";
    for (const auto& t : result) {
        std::cout << "- " << t.name
                  << " (time=" << t.duration
                  << ", importance=" << t.importance << ")\n";
        total_time += t.duration;
        total_importance += t.importance;
    }

    std::cout << "\nTotal time: " << total_time
              << "\nTotal importance: " << total_importance
              << "\nExecution time: " << time_us / 1000.0 << " ms\n";

    return 0;
}
