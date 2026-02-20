#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>

void generate_file(const std::string& filename, int task_count) {
    std::ofstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    // Task names
    std::vector<std::string> names = {
        "Email", "Meeting", "Homework", "Workout", "Shopping",
        "Project", "Reading", "Coding", "Cleaning", "Call",
        "Report", "Planning", "Studying", "Presentation", "Research"
    };

    // Random engine
    std::mt19937 rng(std::random_device{}());

    // Importance
    std::uniform_int_distribution<int> importance_dist(1, 5);

    // Name
    std::uniform_int_distribution<int> name_dist(0, names.size() - 1);

    // Noise for duration
    std::normal_distribution<double> noise_dist(0.0, 1.5);

    // Probability of "good" task
    std::bernoulli_distribution lucky_task(0.15); // 15%

    for (int i = 1; i <= task_count; i++) {
        int importance = importance_dist(rng);

        int duration;
        if (lucky_task(rng)) {
            // occasionally very good task
            duration = std::max(1, importance);
        } else {
            // main correlation
            int base = importance * 3;
            duration = std::max(1, static_cast<int>(base + noise_dist(rng)));
        }

        // clamp duration
        duration = std::min(duration, 20);

        std::string name =
            names[name_dist(rng)] + "_" + std::to_string(i);

        file << name << " "
             << duration << " "
             << importance << "\n";
    }
}

int main() {
    try {
        generate_file("data/small.txt", 10);
        generate_file("data/test1.txt", 15);
        generate_file("data/test2.txt", 30);
        generate_file("data/test3.txt", 50);
        generate_file("data/medium.txt", 100);
        generate_file("data/test4.txt", 300);
        generate_file("data/test5.txt", 500);
        generate_file("data/large.txt", 700);
        generate_file("data/test6.txt", 850);
        generate_file("data/test7.txt", 1000);
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }

    std::cout << "Task data generated successfully.\n";
    return 0;
}
