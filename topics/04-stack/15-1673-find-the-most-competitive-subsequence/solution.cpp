/*
 * 1673. Find the Most Competitive Subsequence  |  Medium  |  Stack
 * Link: https://leetcode.com/problems/find-the-most-competitive-subsequence/
 *
 * Problem: Lexicographically smallest subsequence of length k.
 *
 * Examples:
 *   [3,5,2,6], k=2               -> [2,6]
 *   [2,4,3,3,5,4,9,6], k=4       -> [2,3,3,4]
 *   [1,2,3], k=3                 -> [1,2,3]
 *   [5,4,3,2,1], k=1             -> [1]
 *
 * Approaches:
 *   1. Pick the window minimum k times   O(n*k) time, O(1) extra space
 *   2. Monotonic stack  ⭐               O(n) time, O(k) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Pick the Window Minimum k Times ----------
vector<int> mostCompetitiveScan(const vector<int>& a, int k) {
    int n = a.size(), from = 0;
    vector<int> res;
    for (int j = 0; j < k; j++) {
        int best = from;
        for (int i = from; i <= n - (k - j); i++)     // must leave k-j-1 elements after
            if (a[i] < a[best]) best = i;
        res.push_back(a[best]);
        from = best + 1;
    }
    return res;
}

// ---------- Approach 2: Monotonic Stack ⭐ ----------
vector<int> mostCompetitive(const vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && st.back() > nums[i] && (int)st.size() - 1 + (n - i) >= k)
            st.pop_back();                             // still enough elements left to reach k
        if ((int)st.size() < k) st.push_back(nums[i]);
    }
    return st;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<pair<vector<int>, int>> tests = {{{3, 5, 2, 6}, 2}, {{2, 4, 3, 3, 5, 4, 9, 6}, 4}, {{1, 2, 3}, 3}, {{5, 4, 3, 2, 1}, 1}};
    for (auto& [a, k] : tests) {
        cout << "scan : " << str(mostCompetitiveScan(a, k)) << "\n";
        cout << "stack: " << str(mostCompetitive(a, k)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - (int)st.size() - 1 avoids unsigned wrap-around when the stack size is 0.
 * - A vector is returned directly as the answer stack (bottom = first element).
 * - Strict `<` in the scan keeps the FIRST minimum, leaving the most room after it.
 */
