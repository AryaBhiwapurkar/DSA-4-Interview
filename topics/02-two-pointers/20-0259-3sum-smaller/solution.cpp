/*
 * 0259. 3Sum Smaller  |  Medium  |  Two Pointers  (Premium)
 * Link: https://leetcode.com/problems/3sum-smaller/
 *
 * Problem: Count index triplets i < j < k with nums[i] + nums[j] + nums[k] < target.
 *
 * Examples:
 *   [-2,0,1,3], target 2   -> 2
 *   [],         target 0   -> 0
 *   [0],        target 0   -> 0
 *   [3,1,0,-2], target 4   -> 3
 *   [1,1,1,1],  target 4   -> 4
 *
 * Approaches:
 *   1. Brute force                  O(n^3) time, O(1) space
 *   2. Sort + two pointers  ⭐      O(n^2) time, O(1) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Brute Force ----------
int threeSumSmallerBrute(const vector<int>& a, int target) {
    int n = a.size(), cnt = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            for (int k = j + 1; k < n; k++)
                if (a[i] + a[j] + a[k] < target) cnt++;
    return cnt;
}

// ---------- Approach 2: Sort + Two Pointers ⭐ ----------
int threeSumSmaller(vector<int> nums, int target) {
    sort(nums.begin(), nums.end());            // the count doesn't depend on order
    int n = nums.size(), cnt = 0;
    for (int i = 0; i + 2 < n; i++) {
        int l = i + 1, r = n - 1;
        while (l < r) {
            if (nums[i] + nums[l] + nums[r] < target) {
                cnt += r - l;                  // every r' in (l, r] works with this l
                l++;
            } else {
                r--;
            }
        }
    }
    return cnt;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{-2, 0, 1, 3}, 2}, {{}, 0}, {{0}, 0}, {{3, 1, 0, -2}, 4}, {{1, 1, 1, 1}, 4}};
    for (auto& [a, t] : tests) {
        cout << "brute : " << threeSumSmallerBrute(a, t) << "\n";
        cout << "twoPtr: " << threeSumSmaller(a, t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Taking nums by value lets the function sort its own copy.
 * - i + 2 < n (not i < n - 2) avoids unsigned/negative trouble when n < 2.
 * - cnt += r - l counts a whole block of valid pairs in O(1).
 */
