/*
 * 0630. Course Schedule III  |  Hard  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/course-schedule-iii/
 *
 * Problem: Courses [duration, lastDay], taken one at a time from day 1.
 *          Return the max number of courses finished by their deadlines.
 *
 * Examples:
 *   [[100,200],[200,1300],[1000,1250],[2000,3200]]   -> 3
 *   [[1,2]]                                          -> 1
 *   [[3,2],[4,3]]                                    -> 0
 *   [[5,5],[4,6],[2,6]]                              -> 2
 *   [[7,17],[3,12],[10,20],[9,10],[5,20],[10,19],[4,18]] -> 4
 *
 * Approaches:
 *   1. Sort by deadline + DP over time     O(n * D) time, O(D) space
 *   2. Sort by deadline + max-heap  ⭐     O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Courses = vector<vector<int>>;

Courses byDeadline(Courses c) {
    sort(c.begin(), c.end(), [](auto& a, auto& b) { return a[1] < b[1]; });
    return c;
}

// ---------- Approach 1: Sort by Deadline + DP over Time ----------
int scheduleCourseDP(const Courses& courses) {
    Courses c = byDeadline(courses);
    int D = c.back()[1];
    vector<int> dp(D + 1, -1);                  // dp[t] = most courses with total duration exactly t
    dp[0] = 0;
    for (auto& x : c)
        for (int t = x[1]; t >= x[0]; t--)      // backwards: each course used once
            if (dp[t - x[0]] >= 0) dp[t] = max(dp[t], dp[t - x[0]] + 1);
    return *max_element(dp.begin(), dp.end());
}

// ---------- Approach 2: Sort by Deadline + Max-heap ⭐ ----------
int scheduleCourse(const Courses& courses) {
    priority_queue<int> taken;                  // durations of courses kept
    int time = 0;
    for (auto& x : byDeadline(courses)) {
        taken.push(x[0]);
        time += x[0];
        if (time > x[1]) {                      // late: drop the longest course so far
            time -= taken.top();
            taken.pop();
        }
    }
    return taken.size();
}

// ---------- Driver ----------
int main() {
    vector<Courses> tests = {{{100, 200}, {200, 1300}, {1000, 1250}, {2000, 3200}},
                             {{1, 2}},
                             {{3, 2}, {4, 3}},
                             {{5, 5}, {4, 6}, {2, 6}},
                             {{7, 17}, {3, 12}, {10, 20}, {9, 10}, {5, 20}, {10, 19}, {4, 18}}};
    for (auto& c : tests) {
        cout << "dp  : " << scheduleCourseDP(c) << "\n";
        cout << "heap: " << scheduleCourse(c) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<int> is a max-heap by default.
 * - Taking the Courses parameter by value lets byDeadline sort a copy.
 * - Iterating t downwards is the 0/1-knapsack trick: each course counts once.
 */
