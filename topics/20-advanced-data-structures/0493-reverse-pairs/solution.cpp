/*
 * 0493. Reverse Pairs  |  Hard  |  Advanced Data Structures
 * Link: https://leetcode.com/problems/reverse-pairs/
 *
 * Problem: Count pairs i < j with nums[i] > 2 * nums[j].
 *
 * Examples:
 *   [1,3,2,3,1]            -> 2
 *   [2,4,3,5,1]            -> 3
 *   [5,4,3,2,1]            -> 4
 *   [-5,-5]                -> 1
 *   [INT_MAX x 6]          -> 0
 *
 * Approaches:
 *   1. Brute force                         O(n^2) time, O(1) space
 *   2. Merge sort counting  ⭐             O(n log n) time, O(n) space   <- go-to
 *   3. Fenwick tree over compressed 2x     O(n log n) time, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Brute Force ----------
int reversePairsBrute(const vector<int>& nums) {
    int cnt = 0, n = nums.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (nums[i] > 2LL * nums[j]) cnt++;
    return cnt;
}

// ---------- Approach 2: Merge Sort Counting ⭐ ----------
int sortCount(vector<int>& a, int lo, int hi) {   // [lo, hi)
    if (hi - lo <= 1) return 0;
    int mid = (lo + hi) / 2;
    int cnt = sortCount(a, lo, mid) + sortCount(a, mid, hi);
    int j = mid;
    for (int i = lo; i < mid; i++) {           // both halves sorted: j only moves forward
        while (j < hi && a[i] > 2LL * a[j]) j++;
        cnt += j - mid;
    }
    inplace_merge(a.begin() + lo, a.begin() + mid, a.begin() + hi);   // count first, then merge
    return cnt;
}

int reversePairs(vector<int> nums) {           // by value: we sort a copy
    return sortCount(nums, 0, nums.size());
}

// ---------- Approach 3: Fenwick Tree over Compressed 2x ----------
int reversePairsBIT(const vector<int>& nums) {
    vector<long long> dbl;
    for (int x : nums) dbl.push_back(2LL * x);
    sort(dbl.begin(), dbl.end());
    dbl.erase(unique(dbl.begin(), dbl.end()), dbl.end());
    int k = dbl.size(), cnt = 0;
    vector<int> t(k + 1, 0);
    for (int i = nums.size() - 1; i >= 0; i--) {
        int below = lower_bound(dbl.begin(), dbl.end(), (long long)nums[i]) - dbl.begin();   // # of 2x values < nums[i]
        for (int j = below; j > 0; j -= j & -j) cnt += t[j];
        int r = lower_bound(dbl.begin(), dbl.end(), 2LL * nums[i]) - dbl.begin() + 1;
        for (int j = r; j <= k; j += j & -j) t[j]++;
    }
    return cnt;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{1, 3, 2, 3, 1}, {2, 4, 3, 5, 1}, {5, 4, 3, 2, 1}, {-5, -5}, vector<int>(6, INT_MAX)};
    for (auto& t : tests) {
        cout << "brute    : " << reversePairsBrute(t) << "\n";
        cout << "mergesort: " << reversePairs(t) << "\n";
        cout << "fenwick  : " << reversePairsBIT(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - 2LL * a[j] promotes to long long before multiplying (2 * a[j] would overflow int).
 * - inplace_merge(first, middle, last) merges two sorted adjacent ranges.
 * - vector<int>(6, INT_MAX) builds a test of six INT_MAX values.
 */
