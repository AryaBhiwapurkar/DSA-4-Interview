/*
 * 1306. Jump Game III  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/jump-game-iii/
 *
 * Problem: From i jump to i + arr[i] or i - arr[i]; can you reach any index with value 0?
 *
 * Examples:
 *   [4,2,3,0,3,1,2], start=5   -> true
 *   [4,2,3,0,3,1,2], start=0   -> true
 *   [3,0,2,1,2],     start=2   -> false
 *   [0],             start=0   -> true
 *   [1,1,1],         start=1   -> false
 *
 * Approaches:
 *   1. Recursive DFS   O(n) time, O(n) recursion
 *   2. BFS  ⭐         O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Recursive DFS ----------
bool dfs(const vector<int>& arr, int i, vector<bool>& seen) {
    if (i < 0 || i >= (int)arr.size() || seen[i]) return false;
    if (arr[i] == 0) return true;
    seen[i] = true;
    return dfs(arr, i + arr[i], seen) || dfs(arr, i - arr[i], seen);
}

bool canReachDFS(const vector<int>& arr, int start) {
    vector<bool> seen(arr.size(), false);
    return dfs(arr, start, seen);
}

// ---------- Approach 2: BFS ⭐ ----------
bool canReach(const vector<int>& arr, int start) {
    int n = arr.size();
    vector<bool> seen(n, false);
    queue<int> q;
    q.push(start);
    seen[start] = true;
    while (!q.empty()) {
        int i = q.front();
        q.pop();
        if (arr[i] == 0) return true;
        for (int j : {i + arr[i], i - arr[i]})
            if (j >= 0 && j < n && !seen[j]) {   // in bounds and new
                seen[j] = true;
                q.push(j);
            }
    }
    return false;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{4, 2, 3, 0, 3, 1, 2}, 5}, {{4, 2, 3, 0, 3, 1, 2}, 0}, {{3, 0, 2, 1, 2}, 2},
                                            {{0}, 0}, {{1, 1, 1}, 1}};
    cout << boolalpha;
    for (auto& [arr, s] : tests) {
        cout << "dfs: " << canReachDFS(arr, s) << "\n";
        cout << "bfs: " << canReach(arr, s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - for (int j : {a, b}) loops over an initializer list of the two jump targets.
 * - || short-circuits: the second DFS runs only if the first fails.
 * - Mark visited when pushing, so each index enters the queue once.
 */
