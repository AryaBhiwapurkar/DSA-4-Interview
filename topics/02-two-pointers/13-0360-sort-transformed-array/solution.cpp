/*
 * 0360. Sort Transformed Array  |  Medium  |  Two Pointers  (Premium)
 * Link: https://leetcode.com/problems/sort-transformed-array/
 *
 * Problem: Apply f(x) = ax^2 + bx + c to a sorted array; return the results sorted.
 *
 * Examples:
 *   [-4,-2,2,4], a=1,  b=3,  c=5   -> [3,9,15,33]
 *   [-4,-2,2,4], a=-1, b=3,  c=5   -> [-23,-5,1,7]
 *   [-1,0,3],    a=0,  b=-2, c=1   -> [-5,1,3]
 *   [5],         a=2,  b=0,  c=0   -> [50]
 *
 * Approaches:
 *   1. Transform and sort                  O(n log n) time, O(n) space
 *   2. Two pointers from both ends  ⭐     O(n) time, O(n) output   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Transform and Sort ----------
vector<int> sortTransformedArraySort(const vector<int>& nums, int a, int b, int c) {
    vector<int> res;
    for (int x : nums) res.push_back(a * x * x + b * x + c);
    sort(res.begin(), res.end());
    return res;
}

// ---------- Approach 2: Two Pointers from Both Ends ⭐ ----------
vector<int> sortTransformedArray(const vector<int>& nums, int a, int b, int c) {
    auto f = [&](int x) { return a * x * x + b * x + c; };
    int n = nums.size(), l = 0, r = n - 1;
    vector<int> res(n);
    if (a >= 0) {                              // opens up (or a line): ends hold the largest
        for (int k = n - 1; l <= r; k--) {
            int fl = f(nums[l]), fr = f(nums[r]);
            if (fl > fr) { res[k] = fl; l++; } else { res[k] = fr; r--; }
        }
    } else {                                   // opens down: ends hold the smallest
        for (int k = 0; l <= r; k++) {
            int fl = f(nums[l]), fr = f(nums[r]);
            if (fl < fr) { res[k] = fl; l++; } else { res[k] = fr; r--; }
        }
    }
    return res;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<tuple<vector<int>, int, int, int>> tests = {
        {{-4, -2, 2, 4}, 1, 3, 5}, {{-4, -2, 2, 4}, -1, 3, 5}, {{-1, 0, 3}, 0, -2, 1}, {{5}, 2, 0, 0}};
    for (auto& [v, a, b, c] : tests) {
        cout << "sort  : " << str(sortTransformedArraySort(v, a, b, c)) << "\n";
        cout << "twoPtr: " << str(sortTransformedArray(v, a, b, c)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - auto f = [&](int x) { ... }; captures a, b, c by reference for a local helper.
 * - for (int k = n - 1; l <= r; k--) puts the write index in the loop header.
 * - auto& [v, a, b, c] unpacks a tuple in a range-for.
 */
