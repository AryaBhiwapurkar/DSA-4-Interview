/*
 * 0658. Find K Closest Elements  |  Medium  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/find-k-closest-elements/
 *
 * Problem: From a sorted array, return the k values closest to x, ascending
 *          (equal distance: the smaller value wins).
 *
 * Examples:
 *   [1,2,3,4,5],     k=4, x=3    -> [1,2,3,4]
 *   [1,1,2,3,4,5],   k=4, x=-1   -> [1,1,2,3]
 *   [1,3,5,7],       k=2, x=4    -> [3,5]
 *   [1,1,1,10,10,10], k=1, x=9   -> [10]
 *   [1,2,3],         k=3, x=100  -> [1,2,3]
 *
 * Approaches:
 *   1. Sort by distance                 O(n log n) time, O(n) space
 *   2. Max-heap of size k               O(n log k) time, O(k) space
 *   3. Binary search window start  ⭐   O(log(n-k) + k) time, O(1) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Sort by Distance ----------
vector<int> findClosestElementsSort(vector<int> arr, int k, int x) {
    sort(arr.begin(), arr.end(), [x](int a, int b) {
        return make_pair(abs(a - x), a) < make_pair(abs(b - x), b);
    });
    vector<int> res(arr.begin(), arr.begin() + k);
    sort(res.begin(), res.end());
    return res;
}

// ---------- Approach 2: Max-heap of Size k ----------
vector<int> findClosestElementsHeap(const vector<int>& arr, int k, int x) {
    priority_queue<pair<int, int>> pq;         // (distance, value): top = farthest, larger on ties
    for (int v : arr) {
        pq.push({abs(v - x), v});
        if ((int)pq.size() > k) pq.pop();
    }
    vector<int> res;
    while (!pq.empty()) { res.push_back(pq.top().second); pq.pop(); }
    sort(res.begin(), res.end());
    return res;
}

// ---------- Approach 3: Binary Search Window Start ⭐ ----------
vector<int> findClosestElements(const vector<int>& arr, int k, int x) {
    int lo = 0, hi = (int)arr.size() - k;      // start is in [0, n - k]
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (x - arr[mid] > arr[mid + k] - x) lo = mid + 1;   // left end strictly worse
        else hi = mid;                                       // ties keep the smaller values
    }
    return vector<int>(arr.begin() + lo, arr.begin() + lo + k);
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<tuple<vector<int>, int, int>> tests = {{{1, 2, 3, 4, 5}, 4, 3}, {{1, 1, 2, 3, 4, 5}, 4, -1},
                                                  {{1, 3, 5, 7}, 2, 4}, {{1, 1, 1, 10, 10, 10}, 1, 9},
                                                  {{1, 2, 3}, 3, 100}};
    for (auto& [arr, k, x] : tests) {
        cout << "sort  : " << str(findClosestElementsSort(arr, k, x)) << "\n";
        cout << "heap  : " << str(findClosestElementsHeap(arr, k, x)) << "\n";
        cout << "window: " << str(findClosestElements(arr, k, x)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - make_pair(dist, value) < make_pair(...) compares by distance, then value.
 * - Lambda capture [x] gives the comparator access to the target.
 * - vector<int>(it, it + k) copies a subrange.
 * - Size-k max-heap: push, then pop when size > k; the k smallest keys remain.
 */
