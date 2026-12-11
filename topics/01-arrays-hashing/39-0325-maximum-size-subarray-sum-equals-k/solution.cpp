/*
 * 0325. Maximum Size Subarray Sum Equals k  |  Medium  |  Arrays & Hashing  (Premium)
 * Link: https://leetcode.com/problems/maximum-size-subarray-sum-equals-k/
 *
 * Problem: Length of the longest subarray with sum exactly k (0 if none).
 *
 * Examples:
 *   [1,-1,5,-2,3],  k = 3   -> 4
 *   [-2,-1,2,1],    k = 1   -> 2
 *   [1,2,3],        k = 10  -> 0
 *   [1,1,0],        k = 1   -> 2
 *   [3,-3,3],       k = 3   -> 3
 *
 * Approaches:
 *   1. All subarrays, running sum           O(n^2) time, O(1) space
 *   2. Prefix sum + first-index map  ⭐     O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: All Subarrays with Running Sum ----------
int maxSubArrayLenBrute(const vector<int>& nums, int k) {
    int n = nums.size(), best = 0;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (sum == k) best = max(best, j - i + 1);
        }
    }
    return best;
}

// ---------- Approach 2: Prefix Sum + First-index Map ⭐ ----------
int maxSubArrayLen(const vector<int>& nums, int k) {
    unordered_map<long long, int> first{{0, -1}};   // prefix value -> earliest index
    long long p = 0;
    int best = 0;
    for (int j = 0; j < (int)nums.size(); j++) {
        p += nums[j];
        auto it = first.find(p - k);
        if (it != first.end()) best = max(best, j - it->second);
        first.emplace(p, j);                         // emplace never overwrites: first index wins
    }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{1, -1, 5, -2, 3}, 3}, {{-2, -1, 2, 1}, 1}, {{1, 2, 3}, 10},
                                            {{1, 1, 0}, 1},         {{3, -3, 3}, 3}};
    for (auto& [nums, k] : tests) {
        cout << "brute : " << maxSubArrayLenBrute(nums, k) << "\n";
        cout << "prefix: " << maxSubArrayLen(nums, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - m.emplace(key, val) inserts only if key is absent, which keeps the earliest index.
 * - long long prefix sums: 2*10^5 values of 10^4 overflow int.
 * - m.find(x) checks existence without inserting a default like m[x] would.
 */
