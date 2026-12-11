/*
 * 1054. Distant Barcodes  |  Medium  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/distant-barcodes/
 *
 * Problem: Rearrange so no two adjacent values are equal (an answer exists).
 *          Any valid answer is accepted; the driver also prints whether it's valid.
 *
 * Examples:
 *   [1,1,1,2,2,2]          -> e.g. [2,1,2,1,2,1]
 *   [1,1,1,1,2,2,3,3]      -> e.g. [1,3,1,3,1,2,1,2]
 *   [7]                    -> [7]
 *   [5,5,4,4,4]            -> e.g. [4,5,4,5,4]
 *
 * Approaches:
 *   1. Max-heap greedy                 O(n log k) time, O(k) space
 *   2. Count + even/odd fill  ⭐       O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Max-heap Greedy ----------
vector<int> rearrangeBarcodesHeap(const vector<int>& b) {
    map<int, int> cnt;
    for (int x : b) cnt[x]++;
    priority_queue<pair<int, int>> pq;          // (count, -value): ties -> smaller value first
    for (auto [v, c] : cnt) pq.push({c, -v});
    vector<int> res;
    while (!pq.empty()) {
        auto [c1, v1] = pq.top();
        pq.pop();
        if (!res.empty() && res.back() == -v1) { // can't repeat: use the next one first
            auto [c2, v2] = pq.top();
            pq.pop();
            res.push_back(-v2);
            if (c2 > 1) pq.push({c2 - 1, v2});
            pq.push({c1, v1});                  // the top goes back unchanged
        } else {
            res.push_back(-v1);
            if (c1 > 1) pq.push({c1 - 1, v1});
        }
    }
    return res;
}

// ---------- Approach 2: Count + Even/Odd Fill ⭐ ----------
vector<int> rearrangeBarcodes(const vector<int>& barcodes) {
    map<int, int> cnt;
    for (int x : barcodes) cnt[x]++;
    vector<pair<int, int>> order(cnt.begin(), cnt.end());   // (value, count), value ascending
    stable_sort(order.begin(), order.end(), [](auto& a, auto& b) { return a.second > b.second; });
    int n = barcodes.size(), pos = 0;
    vector<int> res(n);
    for (auto [v, c] : order)
        while (c--) {
            res[pos] = v;
            pos += 2;
            if (pos >= n) pos = 1;              // evens done: continue with odd slots
        }
    return res;
}

// ---------- Driver ----------
string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    bool ok = true;
    for (size_t i = 1; i < v.size(); i++) ok &= v[i] != v[i - 1];
    return s + "] valid=" + (ok ? "true" : "false");
}

int main() {
    vector<vector<int>> tests = {{1, 1, 1, 2, 2, 2}, {1, 1, 1, 1, 2, 2, 3, 3}, {7}, {5, 5, 4, 4, 4}};
    for (auto& b : tests) {
        cout << "heap    : " << show(rearrangeBarcodesHeap(b)) << "\n";
        cout << "evenOdd : " << show(rearrangeBarcodes(b)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Pushing (count, -value) into a max-heap breaks ties toward the smaller value.
 * - vector<pair<int,int>> order(cnt.begin(), cnt.end()) copies a map into a vector.
 * - stable_sort keeps the value-ascending order among equal counts.
 */
