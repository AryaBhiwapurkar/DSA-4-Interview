/*
 * 2104. Sum of Subarray Ranges  |  Medium  |  Stack
 * Link: https://leetcode.com/problems/sum-of-subarray-ranges/
 *
 * Problem: Sum over all subarrays of (max - min).
 *
 * Examples:
 *   [1,2,3]          -> 4
 *   [1,3,3]          -> 4
 *   [4,-2,-3,4,1]    -> 59
 *   [5]              -> 0
 *   [2,2,2]          -> 0
 *
 * Approaches:
 *   1. Running min/max per start           O(n^2) time, O(1) space
 *   2. Monotonic-stack contribution  ⭐    O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Running Min/Max per Start ----------
long long subArrayRangesBrute(const vector<int>& a) {
    long long total = 0;
    for (size_t i = 0; i < a.size(); i++) {
        int lo = a[i], hi = a[i];
        for (size_t j = i; j < a.size(); j++) {
            lo = min(lo, a[j]);
            hi = max(hi, a[j]);
            total += hi - lo;
        }
    }
    return total;
}

// ---------- Approach 2: Monotonic-Stack Contribution ⭐ ----------
long long sumOfMins(const vector<long long>& a) {      // LC 907 without the modulo
    int n = a.size();
    long long total = 0;
    vector<int> st;                                      // indices, values increasing
    for (int i = 0; i <= n; i++) {
        long long cur = i < n ? a[i] : LLONG_MIN;        // sentinel flushes the stack
        while (!st.empty() && a[st.back()] >= cur) {     // >= here, < on the left: ties counted once
            int j = st.back();
            st.pop_back();
            long long left = j - (st.empty() ? -1 : st.back()), right = i - j;
            total += a[j] * left * right;
        }
        st.push_back(i);
    }
    return total;
}

long long subArrayRanges(const vector<int>& nums) {
    vector<long long> a(nums.begin(), nums.end()), neg;
    for (long long v : a) neg.push_back(-v);
    return -sumOfMins(neg) - sumOfMins(a);               // sum of max = -(sum of min of negated)
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{1, 2, 3}, {1, 3, 3}, {4, -2, -3, 4, 1}, {5}, {2, 2, 2}};
    for (auto& t : tests) {
        cout << "brute: " << subArrayRangesBrute(t) << "\n";
        cout << "stack: " << subArrayRanges(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<long long> a(nums.begin(), nums.end()) widens ints while copying.
 * - LLONG_MIN as a sentinel value pops every remaining index at i == n.
 * - vector used as a stack: push_back / back / pop_back.
 */
