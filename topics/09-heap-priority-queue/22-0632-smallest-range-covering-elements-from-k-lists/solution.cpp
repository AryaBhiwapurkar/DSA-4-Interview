/*
 * 0632. Smallest Range Covering Elements from K Lists  |  Hard  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/
 *
 * Problem: Smallest [a, b] containing at least one number from each of k
 *          sorted lists (smaller width wins; equal width -> smaller a).
 *
 * Examples:
 *   [[4,10,15,24,26],[0,9,12,20],[5,18,22,30]]   -> [20,24]
 *   [[1,2,3],[1,2,3],[1,2,3]]                    -> [1,1]
 *   [[1,5],[3]]                                  -> [1,3]
 *   [[10]]                                       -> [10,10]
 *   [[1,9],[4,12]]                               -> [1,4]
 *
 * Approaches:
 *   1. Merge + sliding window          O(N log N) time, O(N) space
 *   2. Min-heap + running max  ⭐      O(N log k) time, O(k) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Merge + Sliding Window ----------
vector<int> smallestRangeWindow(const vector<vector<int>>& nums) {
    int k = nums.size();
    vector<pair<int, int>> all;                // (value, list)
    for (int i = 0; i < k; i++)
        for (int v : nums[i]) all.push_back({v, i});
    sort(all.begin(), all.end());
    vector<int> cnt(k, 0);
    int covered = 0, a = 0, b = INT_MAX;
    for (int l = 0, r = 0; r < (int)all.size(); r++) {
        if (cnt[all[r].second]++ == 0) covered++;
        while (covered == k) {                 // shrink while every list is still present
            if (all[r].first - all[l].first < b - a) { a = all[l].first; b = all[r].first; }
            if (--cnt[all[l].second] == 0) covered--;
            l++;
        }
    }
    return {a, b};
}

// ---------- Approach 2: Min-heap + Running Max ⭐ ----------
vector<int> smallestRange(const vector<vector<int>>& nums) {
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;   // (value, list, idx)
    int hi = INT_MIN;
    for (int i = 0; i < (int)nums.size(); i++) {
        pq.push({nums[i][0], i, 0});
        hi = max(hi, nums[i][0]);
    }
    int a = 0, b = INT_MAX;
    while (true) {
        auto [lo, i, j] = pq.top();
        pq.pop();
        if (hi - lo < b - a) { a = lo; b = hi; }             // strict: keeps the smaller start on ties
        if (j + 1 == (int)nums[i].size()) break;             // list i exhausted: can't cover anymore
        pq.push({nums[i][j + 1], i, j + 1});
        hi = max(hi, nums[i][j + 1]);                        // max only grows
    }
    return {a, b};
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{4, 10, 15, 24, 26}, {0, 9, 12, 20}, {5, 18, 22, 30}},
                                         {{1, 2, 3}, {1, 2, 3}, {1, 2, 3}},
                                         {{1, 5}, {3}},
                                         {{10}},
                                         {{1, 9}, {4, 12}}};
    for (auto& t : tests) {
        auto w = smallestRangeWindow(t), h = smallestRange(t);
        cout << "window: [" << w[0] << "," << w[1] << "]\n";
        cout << "heap  : [" << h[0] << "," << h[1] << "]\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - tuple<int,int,int> with greater<> gives a min-heap by value first.
 * - auto [lo, i, j] = pq.top(); copies the tuple before pop().
 * - if (cnt[x]++ == 0) covered++; counts a list the first time it enters the window.
 * - b = INT_MAX, a = 0 makes the first real range always "smaller"; b - a never overflows.
 */
