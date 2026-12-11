/*
 * 0370. Range Addition  |  Medium  |  Intervals  (Premium)
 * Link: https://leetcode.com/problems/range-addition/
 *
 * Problem: Start with `length` zeros; each update [start, end, inc] adds inc to
 *          indices start..end (inclusive). Return the final array.
 *
 * Examples:
 *   5,  [[1,3,2],[2,4,3],[0,2,-2]]     -> [-2,0,3,5,3]
 *   10, [[2,4,6],[5,6,8],[1,9,-4]]     -> [0,-4,2,2,2,4,4,-4,-4,-4]
 *   3,  []                             -> [0,0,0]
 *   1,  [[0,0,7],[0,0,-2]]             -> [5]
 *
 * Approaches:
 *   1. Apply each update directly   O(n * k) time, O(1) extra
 *   2. Difference array  ⭐          O(n + k) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Apply Each Update Directly ----------
vector<int> getModifiedArrayBrute(int length, const vector<vector<int>>& updates) {
    vector<int> a(length, 0);
    for (auto& u : updates)
        for (int i = u[0]; i <= u[1]; i++) a[i] += u[2];
    return a;
}

// ---------- Approach 2: Difference Array ⭐ ----------
vector<int> getModifiedArray(int length, const vector<vector<int>>& updates) {
    vector<int> diff(length + 1, 0);           // one spare slot for end + 1
    for (auto& u : updates) {
        diff[u[0]] += u[2];
        diff[u[1] + 1] -= u[2];                // stop adding after the inclusive end
    }
    vector<int> a(length);
    int run = 0;
    for (int i = 0; i < length; i++) a[i] = run += diff[i];
    return a;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<pair<int, vector<vector<int>>>> tests = {{5, {{1, 3, 2}, {2, 4, 3}, {0, 2, -2}}},
                                                    {10, {{2, 4, 6}, {5, 6, 8}, {1, 9, -4}}},
                                                    {3, {}},
                                                    {1, {{0, 0, 7}, {0, 0, -2}}}};
    for (auto& [n, ups] : tests) {
        cout << "brute: " << str(getModifiedArrayBrute(n, ups)) << "\n";
        cout << "diff : " << str(getModifiedArray(n, ups)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<int> diff(length + 1, 0) adds a padding slot so diff[end + 1] never goes out of bounds.
 * - a[i] = run += diff[i] updates the running sum and stores it in one expression.
 * - std::partial_sum(diff.begin(), diff.end() - 1, a.begin()) would do the same prefix pass.
 */
