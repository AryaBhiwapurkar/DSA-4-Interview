/*
 * 1095. Find in Mountain Array  |  Hard  |  Binary Search
 * Link: https://leetcode.com/problems/find-in-mountain-array/
 *
 * Problem: Read a mountain array only via get(k) / length() (<= 100 gets).
 *          Return the smallest index with value == target, or -1.
 *
 * Examples (calls = number of get() calls made by the go-to):
 *   [1,2,3,4,5,3,1], target 3      -> 2
 *   [0,1,2,4,2,1], target 3        -> -1
 *   [3,5,3,2,0], target 3          -> 0
 *   [1,5,2], target 2              -> 2
 *   [1,2,5,3], target 5            -> 2
 *
 * Approaches:
 *   1. Linear scan                  O(n) time and calls, O(1) space
 *   2. Three binary searches  ⭐    O(log n) time and calls, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// Minimal stand-in for LeetCode's interface; counts get() calls.
class MountainArray {
    vector<int> a;
public:
    int calls = 0;
    explicit MountainArray(vector<int> v) : a(move(v)) {}
    int get(int k) { calls++; return a[k]; }
    int length() { return a.size(); }
};

// ---------- Approach 1: Linear Scan ----------
int findInMountainArrayLinear(int target, MountainArray& m) {
    for (int i = 0; i < m.length(); i++)
        if (m.get(i) == target) return i;
    return -1;
}

// ---------- Approach 2: Three Binary Searches ⭐ ----------
int findInMountainArray(int target, MountainArray& m) {
    int n = m.length(), lo = 0, hi = n - 1;
    while (lo < hi) {                          // peak by slope
        int mid = (lo + hi) / 2;
        if (m.get(mid) < m.get(mid + 1)) lo = mid + 1;
        else hi = mid;
    }
    int peak = lo;
    lo = 0, hi = peak;                         // ascending side first: smaller indices
    while (lo <= hi) {
        int mid = (lo + hi) / 2, v = m.get(mid);   // cache: each get costs a call
        if (v == target) return mid;
        if (v < target) lo = mid + 1;
        else hi = mid - 1;
    }
    lo = peak + 1, hi = n - 1;                 // descending side: comparison flipped
    while (lo <= hi) {
        int mid = (lo + hi) / 2, v = m.get(mid);
        if (v == target) return mid;
        if (v > target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 2, 3, 4, 5, 3, 1}, 3}, {{0, 1, 2, 4, 2, 1}, 3},
                                            {{3, 5, 3, 2, 0}, 3}, {{1, 5, 2}, 2}, {{1, 2, 5, 3}, 5}};
    for (auto& [a, t] : tests) {
        MountainArray m1(a), m2(a);
        cout << "linear: " << findInMountainArrayLinear(t, m1) << "\n";
        int r = findInMountainArray(t, m2);
        cout << "binary: " << r << " (calls " << m2.calls << ")\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - explicit MountainArray(vector<int> v) : a(move(v)) {} takes ownership without a copy.
 * - int mid = ..., v = m.get(mid); declares two ints in one statement, caching the read.
 * - lo = 0, hi = peak; uses the comma operator to reassign two variables in one line.
 */
