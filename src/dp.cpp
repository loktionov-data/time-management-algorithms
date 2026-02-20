#include "dp.h"
#include "task.h"

#include <algorithm>
#include <vector>

// Dynamic programming: choose tasks to maximize total importance
std::vector<Task> dynamic_programming(std::vector<Task>& tasks, int available_time) {
    int n = tasks.size();

    // DP table: dp[i][j] = max importance using first i tasks and time j
    std::vector<std::vector<int>> dp(
        n + 1,
        std::vector<int>(available_time + 1, 0)
    );

    // Fill DP table
    for (int i = 1; i <= n; i++) {
        int importance = tasks[i - 1].importance;
        int duration   = tasks[i - 1].duration;

        for (int j = 0; j <= available_time; j++) {
            dp[i][j] = dp[i - 1][j];

            if (j >= duration) {
                dp[i][j] = std::max(
                    dp[i][j],
                    dp[i - 1][j - duration] + importance
                );
            }
        }
    }

    // Reconstruct chosen tasks from DP table
    std::vector<Task> results;
    int t = available_time;

    for (int i = n; i > 0; i--) {
        if (dp[i][t] != dp[i - 1][t]) {
            results.push_back(tasks[i - 1]);
            t -= tasks[i - 1].duration;
        }
    }

    std::reverse(results.begin(), results.end());
    return results;
}