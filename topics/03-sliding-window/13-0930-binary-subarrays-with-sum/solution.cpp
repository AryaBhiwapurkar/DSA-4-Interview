/*
 * 0930. Binary Subarrays With Sum  |  Medium  |  Sliding Window
 * Link: https://leetcode.com/problems/binary-subarrays-with-sum/
 *
 * Problem: Count subarrays of a binary array whose sum equals goal.
 *
 * Examples:
 *   [1,0,1,0,1], goal=2    -> 4
 *   [0,0,0,0,0], goal=0    -> 15
 *   [0,1,1,0], goal=1      -> 4
 *   [1,1,1], goal=4        -> 0
 *
 * Approaches:
 *   1. Brute force                           O(n^2) time, O(1) space
 *   2. Prefix sum + count map                O(n) time, O(n) space
 *   3. atMost(goal) - atMost(goal-1)  ⭐     O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Brute Force ----------
int numSubarraysWithSumBrute(const vector<int>& nums, int goal) {
    int cnt = 0;
    for (size_t i = 0; i < nums.size(); i++) {
        int s = 0;
        for (size_t j = i; j < nums.size(); j++) {
            s += nums[j];
            if (s == goal) cnt++;
            else if (s > goal) break;          // sums only grow
        }
    }
    return cnt;
}

// ---------- Approach 2: Prefix Sum + Count Map ----------
int numSubarraysWithSumPrefix(const vector<int>& nums, int goal) {
    vector<int> freq(nums.size() + 1, 0);      // prefix sums are 0..n
    freq[0] = 1;                               // empty prefix
    int cnt = 0, s = 0;
    for (int x : nums) {
        s += x;
        if (s >= goal) cnt += freq[s - goal];
        freq[s]++;
    }
    return cnt;
}

// ---------- Approach 3: atMost(goal) - atMost(goal-1) ⭐ ----------
int atMost(const vector<int>& nums, int g) {
    if (g < 0) return 0;                       // no subarray has a negative sum
    int cnt = 0, l = 0, s = 0;
    for (int r = 0; r < (int)nums.size(); r++) {
        s += nums[r];
        while (s > g) s -= nums[l++];
        cnt += r - l + 1;
    }
    return cnt;
}

int numSubarraysWithSum(const vector<int>& nums, int goal) { return atMost(nums, goal) - atMost(nums, goal - 1); }

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 0, 1, 0, 1}, 2}, {{0, 0, 0, 0, 0}, 0}, {{0, 1, 1, 0}, 1}, {{1, 1, 1}, 4}};
    for (auto& [v, g] : tests) {
        cout << "brute : " << numSubarraysWithSumBrute(v, g) << "\n";
        cout << "prefix: " << numSubarraysWithSumPrefix(v, g) << "\n";
        cout << "atMost: " << numSubarraysWithSum(v, g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Prefix sums of a binary array lie in 0..n, so a vector replaces the hashmap.
 * - s -= nums[l++]; subtracts the leaving element, then advances l.
 * - The g < 0 guard keeps the window loop from running past r.
 */
