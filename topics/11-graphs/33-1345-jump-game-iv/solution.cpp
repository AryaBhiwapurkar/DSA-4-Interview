/*
 * 1345. Jump Game IV  |  Hard  |  Graphs
 * Link: https://leetcode.com/problems/jump-game-iv/
 *
 * Problem: From i jump to i+1, i-1, or any j with arr[j] == arr[i].
 *          Min jumps from index 0 to the last index.
 *
 * Examples:
 *   [100,-23,-23,404,100,23,23,23,3,404]   -> 3
 *   [7]                                    -> 0
 *   [7,6,9,6,9,6,9,7]                      -> 1
 *   [6,1,9]                                -> 2
 *   [11,22,7,7,7,7,7,7,7,22,13]            -> 3
 *
 * Approaches:
 *   1. BFS, buckets kept                    O(n^2) worst time, O(n) space
 *   2. BFS, clear each bucket after use  ⭐ O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

int bfs(const vector<int>& arr, bool clearBuckets) {
    int n = arr.size();
    if (n == 1) return 0;
    unordered_map<int, vector<int>> same;      // value -> indices holding it
    for (int i = 0; i < n; i++) same[arr[i]].push_back(i);
    vector<bool> seen(n, false);
    queue<int> q;
    q.push(0);
    seen[0] = true;
    for (int steps = 1; !q.empty(); steps++) {
        for (int sz = q.size(); sz > 0; sz--) {
            int i = q.front();
            q.pop();
            vector<int> next = {i - 1, i + 1};
            auto it = same.find(arr[i]);
            if (it != same.end()) {
                next.insert(next.end(), it->second.begin(), it->second.end());
                if (clearBuckets) same.erase(it);   // every index in it is now queued
            }
            for (int j : next) {
                if (j < 0 || j >= n || seen[j]) continue;
                if (j == n - 1) return steps;       // check on push
                seen[j] = true;
                q.push(j);
            }
        }
    }
    return -1;                                  // unreachable (cannot happen: i+1 always exists)
}

// ---------- Approach 1: BFS, Buckets Kept ----------
int minJumpsSlow(const vector<int>& arr) { return bfs(arr, false); }

// ---------- Approach 2: BFS, Clear Each Bucket After Use ⭐ ----------
int minJumps(const vector<int>& arr) { return bfs(arr, true); }

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{100, -23, -23, 404, 100, 23, 23, 23, 3, 404},
                                 {7},
                                 {7, 6, 9, 6, 9, 6, 9, 7},
                                 {6, 1, 9},
                                 {11, 22, 7, 7, 7, 7, 7, 7, 7, 22, 13}};
    for (auto& a : tests) {
        cout << "buckets kept   : " << minJumpsSlow(a) << "\n";
        cout << "buckets cleared: " << minJumps(a) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - auto it = m.find(k); then m.erase(it) erases by iterator, no second lookup.
 * - v.insert(v.end(), b.begin(), b.end()) appends a whole range.
 * - unordered_map<int, vector<int>> handles values up to ±1e8 that can't index an array.
 */
