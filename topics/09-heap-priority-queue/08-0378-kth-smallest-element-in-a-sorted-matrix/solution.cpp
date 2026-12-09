/*
 * 0378. Kth Smallest Element in a Sorted Matrix  |  Medium  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/
 *
 * Problem: n x n matrix, rows and columns sorted ascending; return the k-th
 *          smallest element (duplicates counted).
 *
 * Examples:
 *   [[1,5,9],[10,11,13],[12,13,15]], k=8   -> 13
 *   [[-5]], k=1                            -> -5
 *   [[1,2],[1,3]], k=2                     -> 1
 *   [[1,2],[1,3]], k=3                     -> 2
 *   [[-1000000000,0],[0,1000000000]], k=4  -> 1000000000
 *
 * Approaches:
 *   1. Flatten and sort                O(n^2 log n) time, O(n^2) space
 *   2. Min-heap k-way merge            O(k log n) time, O(n) space
 *   3. Binary search on value  ⭐      O(n log(max-min)) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Flatten and Sort ----------
int kthSmallestSort(const vector<vector<int>>& m, int k) {
    vector<int> all;
    for (auto& row : m) all.insert(all.end(), row.begin(), row.end());
    sort(all.begin(), all.end());
    return all[k - 1];
}

// ---------- Approach 2: Min-heap k-way Merge ----------
int kthSmallestHeap(const vector<vector<int>>& m, int k) {
    int n = m.size();
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;   // (val, row, col)
    for (int r = 0; r < min(n, k); r++) pq.push({m[r][0], r, 0});   // one head per row
    for (int i = 0; i < k - 1; i++) {
        auto [v, r, c] = pq.top();
        pq.pop();
        if (c + 1 < n) pq.push({m[r][c + 1], r, c + 1});
    }
    return get<0>(pq.top());
}

// ---------- Approach 3: Binary Search on Value ⭐ ----------
int countLE(const vector<vector<int>>& m, long long v) {   // staircase from bottom-left
    int n = m.size(), r = n - 1, c = 0, cnt = 0;
    while (r >= 0 && c < n) {
        if (m[r][c] <= v) { cnt += r + 1; c++; }   // whole column up to r counts
        else r--;
    }
    return cnt;
}

int kthSmallest(const vector<vector<int>>& m, int k) {
    long long lo = m[0][0], hi = m.back().back();   // 64-bit: hi - lo can reach 2e9
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (countLE(m, mid) >= k) hi = mid;         // smallest v with count >= k
        else lo = mid + 1;
    }
    return (int)lo;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<vector<int>>, int>> tests = {{{{1, 5, 9}, {10, 11, 13}, {12, 13, 15}}, 8},
                                                    {{{-5}}, 1},
                                                    {{{1, 2}, {1, 3}}, 2},
                                                    {{{1, 2}, {1, 3}}, 3},
                                                    {{{-1000000000, 0}, {0, 1000000000}}, 4}};
    for (auto& [m, k] : tests) {
        cout << "sort  : " << kthSmallestSort(m, k) << "\n";
        cout << "heap  : " << kthSmallestHeap(m, k) << "\n";
        cout << "binary: " << kthSmallest(m, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<T, vector<T>, greater<>> is a min-heap; tuples compare lexicographically.
 * - auto [v, r, c] = pq.top(); unpacks a tuple (copy, safe before pop()).
 * - lo + (hi - lo) / 2 in long long avoids overflow with values at +-1e9.
 * - m.back().back() is the bottom-right (largest) element.
 */
