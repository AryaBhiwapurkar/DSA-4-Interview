/*
 * 1493. Longest Subarray of 1's After Deleting One Element  |  Medium  |  Sliding Window
 * Link: https://leetcode.com/problems/longest-subarray-of-1s-after-deleting-one-element/
 *
 * Problem: Delete exactly one element; longest run of 1s left (0 if none).
 *
 * Examples:
 *   [1,1,0,1]               -> 3
 *   [0,1,1,1,0,1,1,0,1]     -> 5
 *   [1,1,1]                 -> 2
 *   [0,0,0]                 -> 0
 *   [1]                     -> 0
 *
 * Approaches:
 *   1. Try every deletion                O(n^2) time, O(1) space
 *   2. Window with at most one zero  ⭐  O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Try Every Deletion ----------
int longestSubarrayBrute(const vector<int>& nums) {
    int n = nums.size(), best = 0;
    for (int del = 0; del < n; del++) {
        int run = 0;
        for (int i = 0; i < n; i++) {
            if (i == del) continue;            // skip the deleted element
            run = nums[i] ? run + 1 : 0;
            best = max(best, run);
        }
    }
    return best;
}

// ---------- Approach 2: Window with at Most One Zero ⭐ ----------
int longestSubarray(const vector<int>& nums) {
    int l = 0, zeros = 0, best = 0;
    for (int r = 0; r < (int)nums.size(); r++) {
        zeros += nums[r] == 0;
        while (zeros > 1) zeros -= nums[l++] == 0;
        best = max(best, r - l);               // window length - 1 (the deleted element)
    }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{1, 1, 0, 1}, {0, 1, 1, 1, 0, 1, 1, 0, 1}, {1, 1, 1}, {0, 0, 0}, {1}};
    for (auto& v : tests) {
        cout << "brute : " << longestSubarrayBrute(v) << "\n";
        cout << "window: " << longestSubarray(v) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - zeros += nums[r] == 0; adds a bool, which converts to 0 or 1.
 * - zeros -= nums[l++] == 0; tests the leaving element, then advances l.
 * - r - l is the window length minus one, exactly the answer after the deletion.
 */
