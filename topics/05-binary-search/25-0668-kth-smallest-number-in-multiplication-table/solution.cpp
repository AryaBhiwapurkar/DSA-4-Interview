/*
 * 0668. Kth Smallest Number in Multiplication Table  |  Hard  |  Binary Search
 * Link: https://leetcode.com/problems/kth-smallest-number-in-multiplication-table/
 *
 * Problem: k-th smallest value in the m x n table where cell (i, j) = i * j.
 *
 * Examples:
 *   m=3, n=3, k=5   -> 3
 *   m=2, n=3, k=6   -> 6
 *   m=1, n=1, k=1   -> 1
 *   m=2, n=3, k=4   -> 3
 *   m=3, n=4, k=7   -> 4
 *
 * Approaches:
 *   1. Build and sort                 O(mn log mn) time, O(mn) space
 *   2. Min-heap over rows             O(k log m) time, O(m) space
 *   3. Binary search on value  ⭐     O(m log(mn)) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Build and Sort ----------
int findKthNumberSort(int m, int n, int k) {
    vector<int> all;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) all.push_back(i * j);
    sort(all.begin(), all.end());
    return all[k - 1];
}

// ---------- Approach 2: Min-heap over Rows ----------
int findKthNumberHeap(int m, int n, int k) {
    priority_queue<array<int, 2>, vector<array<int, 2>>, greater<>> pq;   // (value, row)
    for (int i = 1; i <= m; i++) pq.push({i, i});
    int val = 0;
    while (k--) {
        auto [v, row] = pq.top();
        pq.pop();
        val = v;
        if (v + row <= row * n) pq.push({v + row, row});   // next cell in the same row
    }
    return val;
}

// ---------- Approach 3: Binary Search on Value ⭐ ----------
int findKthNumber(int m, int n, int k) {
    if (m > n) swap(m, n);                     // loop over the shorter side
    int lo = 1, hi = m * n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        long long cnt = 0;
        for (int i = 1; i <= m; i++) cnt += min(mid / i, n);   // cells <= mid in row i
        if (cnt >= k) hi = mid;                // smallest x with count >= k is a table value
        else lo = mid + 1;
    }
    return lo;
}

// ---------- Driver ----------
int main() {
    vector<array<int, 3>> tests = {{3, 3, 5}, {2, 3, 6}, {1, 1, 1}, {2, 3, 4}, {3, 4, 7}};
    for (auto [m, n, k] : tests) {
        cout << "sort  : " << findKthNumberSort(m, n, k) << "\n";
        cout << "heap  : " << findKthNumberHeap(m, n, k) << "\n";
        cout << "binary: " << findKthNumber(m, n, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<array<int,2>, vector<...>, greater<>> is a min-heap ordered by value first.
 * - for (auto [m, n, k] : tests) unpacks a std::array by value.
 * - long long cnt guards the row-count sum even though m*n fits in int here.
 */
