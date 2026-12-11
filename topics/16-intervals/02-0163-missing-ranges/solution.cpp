/*
 * 0163. Missing Ranges  |  Easy  |  Intervals  (Premium)
 * Link: https://leetcode.com/problems/missing-ranges/
 *
 * Problem: nums is sorted, distinct, inside [lower, upper]. Return the sorted
 *          ranges [a, b] covering exactly the missing numbers of [lower, upper].
 *
 * Examples:
 *   [0,1,3,50,75], 0, 99   -> [[2,2],[4,49],[51,74],[76,99]]
 *   [-1], -1, -1           -> []
 *   [], 1, 1               -> [[1,1]]
 *   [], -3, 3              -> [[-3,3]]
 *   [5], 0, 10             -> [[0,4],[6,10]]
 *
 * Approaches:
 *   1. Check every number in the range   O(upper - lower) time, O(n) space
 *   2. Gap scan with sentinels  ⭐        O(n) time, O(1) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Ranges = vector<vector<int>>;

// ---------- Approach 1: Check Every Number in the Range ----------
Ranges findMissingRangesBrute(const vector<int>& nums, int lower, int upper) {
    unordered_set<int> present(nums.begin(), nums.end());
    Ranges res;
    for (long long x = lower; x <= upper; x++) {
        if (present.count((int)x)) continue;
        if (!res.empty() && res.back()[1] == x - 1) res.back()[1] = (int)x;   // extend the current run
        else res.push_back({(int)x, (int)x});
    }
    return res;
}

// ---------- Approach 2: Gap Scan with Sentinels ⭐ ----------
Ranges findMissingRanges(const vector<int>& nums, int lower, int upper) {
    Ranges res;
    long long prev = (long long)lower - 1;     // sentinel before the array (64-bit: no overflow)
    for (size_t i = 0; i <= nums.size(); i++) {
        long long cur = i < nums.size() ? nums[i] : (long long)upper + 1;   // sentinel after it
        if (cur - prev >= 2) res.push_back({(int)(prev + 1), (int)(cur - 1)});
        prev = cur;
    }
    return res;
}

// ---------- Driver ----------
string str(const Ranges& r) {
    string s = "[";
    for (size_t i = 0; i < r.size(); i++)
        s += (i ? ",[" : "[") + to_string(r[i][0]) + "," + to_string(r[i][1]) + "]";
    return s + "]";
}

int main() {
    vector<tuple<vector<int>, int, int>> tests = {
        {{0, 1, 3, 50, 75}, 0, 99}, {{-1}, -1, -1}, {{}, 1, 1}, {{}, -3, 3}, {{5}, 0, 10}};
    for (auto& [nums, lo, hi] : tests) {
        cout << "brute: " << str(findMissingRangesBrute(nums, lo, hi)) << "\n";
        cout << "gaps : " << str(findMissingRanges(nums, lo, hi)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - (long long)lower - 1 widens before subtracting, so INT_MIN - 1 can't overflow.
 * - Loop to i <= size() and pick a sentinel for the extra step instead of duplicating the body.
 * - res.back()[1] = x extends the last range in place.
 */
