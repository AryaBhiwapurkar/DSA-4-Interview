/*
 * 0477. Total Hamming Distance  |  Medium  |  Bit Manipulation
 * Link: https://leetcode.com/problems/total-hamming-distance/
 *
 * Problem: Sum of Hamming distances over all unordered pairs.
 *
 * Examples:
 *   [4,14,2]   -> 6
 *   [4,14,4]   -> 4
 *   [0]        -> 0
 *   [1,2,3]    -> 4
 *
 * Approaches:
 *   1. All pairs + popcount             O(32 n^2) time, O(1) space
 *   2. Per-bit ones x zeros  ⭐         O(32 n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: All Pairs + Popcount ----------
int totalHammingDistancePairs(const vector<int>& nums) {
    int total = 0;
    for (size_t i = 0; i < nums.size(); i++)
        for (size_t j = i + 1; j < nums.size(); j++) total += __builtin_popcount(nums[i] ^ nums[j]);
    return total;
}

// ---------- Approach 2: Per-bit Ones x Zeros ⭐ ----------
int totalHammingDistance(const vector<int>& nums) {
    long long total = 0, n = nums.size();
    for (int b = 0; b < 32; b++) {
        long long ones = 0;
        for (int x : nums) ones += (x >> b) & 1;
        total += ones * (n - ones);            // pairs that differ at bit b
    }
    return total;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{4, 14, 2}, {4, 14, 4}, {0}, {1, 2, 3}};
    for (auto& t : tests) {
        cout << "pairs : " << totalHammingDistancePairs(t) << "\n";
        cout << "perBit: " << totalHammingDistance(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - (x >> b) & 1 reads bit b.
 * - long long for ones * (n - ones) keeps the habit safe for larger n.
 * - __builtin_popcount(a ^ b) is the one-pair Hamming distance.
 */
