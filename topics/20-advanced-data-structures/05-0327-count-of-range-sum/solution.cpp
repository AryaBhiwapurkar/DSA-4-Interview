/*
 * 0327. Count of Range Sum  |  Hard  |  Advanced Data Structures
 * Link: https://leetcode.com/problems/count-of-range-sum/
 *
 * Problem: Count subarrays whose sum lies in [lower, upper].
 *
 * Examples:
 *   nums=[-2,5,-1], lower=-2, upper=2                              -> 3
 *   nums=[0], lower=0, upper=0                                     -> 1
 *   nums=[1,1,1], lower=2, upper=2                                 -> 2
 *   nums=[-2147483647,0,-2147483647,2147483647], lower=-564, upper=3864   -> 3
 *
 * Approaches:
 *   1. Brute force over pairs                O(n^2) time, O(n) space
 *   2. Merge sort counting  ⭐               O(n log n) time, O(n) space   <- go-to
 *   3. Fenwick over compressed prefixes      O(n log n) time, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<ll> prefixSums(const vector<int>& nums) {
    vector<ll> P(nums.size() + 1, 0);           // P[0] = 0 so subarrays can start at index 0
    for (size_t i = 0; i < nums.size(); i++) P[i + 1] = P[i] + nums[i];
    return P;
}

// ---------- Approach 1: Brute Force over Pairs ----------
int countRangeSumBrute(const vector<int>& nums, int lower, int upper) {
    vector<ll> P = prefixSums(nums);
    int cnt = 0;
    for (size_t i = 0; i < P.size(); i++)
        for (size_t j = i + 1; j < P.size(); j++) cnt += P[j] - P[i] >= lower && P[j] - P[i] <= upper;
    return cnt;
}

// ---------- Approach 2: Merge Sort Counting ⭐ ----------
int sortCount(vector<ll>& P, int lo, int hi, int lower, int upper) {   // range [lo, hi)
    if (hi - lo <= 1) return 0;
    int mid = (lo + hi) / 2;
    int cnt = sortCount(P, lo, mid, lower, upper) + sortCount(P, mid, hi, lower, upper);
    int a = mid, b = mid;                      // both only move forward as P[i] grows
    for (int i = lo; i < mid; i++) {
        while (a < hi && P[a] - P[i] < lower) a++;
        while (b < hi && P[b] - P[i] <= upper) b++;
        cnt += b - a;                          // right-half block with difference in range
    }
    inplace_merge(P.begin() + lo, P.begin() + mid, P.begin() + hi);   // count first, then merge
    return cnt;
}

int countRangeSum(const vector<int>& nums, int lower, int upper) {
    vector<ll> P = prefixSums(nums);
    return sortCount(P, 0, P.size(), lower, upper);
}

// ---------- Approach 3: Fenwick over Compressed Prefixes ----------
int countRangeSumBIT(const vector<int>& nums, int lower, int upper) {
    vector<ll> P = prefixSums(nums), vals = P;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<int> bit(vals.size() + 1, 0);
    auto add = [&](int i) { for (i++; i < (int)bit.size(); i += i & -i) bit[i]++; };
    auto sum = [&](int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };   // count of ranks < i
    int cnt = 0;
    for (ll p : P) {
        int l = lower_bound(vals.begin(), vals.end(), p - upper) - vals.begin();
        int r = upper_bound(vals.begin(), vals.end(), p - lower) - vals.begin();
        cnt += sum(r) - sum(l);                // earlier prefixes in [p - upper, p - lower]
        add(lower_bound(vals.begin(), vals.end(), p) - vals.begin());
    }
    return cnt;
}

// ---------- Driver ----------
int main() {
    vector<tuple<vector<int>, int, int>> tests = {{{-2, 5, -1}, -2, 2}, {{0}, 0, 0}, {{1, 1, 1}, 2, 2},
                                                  {{-2147483647, 0, -2147483647, 2147483647}, -564, 3864}};
    for (auto& [nums, lo, hi] : tests) {
        cout << "brute  : " << countRangeSumBrute(nums, lo, hi) << "\n";
        cout << "merge  : " << countRangeSum(nums, lo, hi) << "\n";
        cout << "fenwick: " << countRangeSumBIT(nums, lo, hi) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - inplace_merge(first, middle, last) merges two adjacent sorted ranges.
 * - sort + unique + erase is the coordinate-compression idiom.
 * - lower_bound/upper_bound turn a value window [x, y] into a rank range [l, r).
 */
