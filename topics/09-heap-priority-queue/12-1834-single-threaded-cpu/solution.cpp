/*
 * 1834. Single-Threaded CPU  |  Medium  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/single-threaded-cpu/
 *
 * Problem: Tasks [enqueue, processing]. An idle CPU runs the available task
 *          with the shortest processing time (tie: smallest index). Return the
 *          processing order.
 *
 * Examples:
 *   [[1,2],[2,4],[3,2],[4,1]]                       -> [0,2,3,1]
 *   [[7,10],[7,12],[7,5],[7,4],[7,2]]               -> [4,3,2,0,1]
 *   [[5,2],[1,1]]                                   -> [1,0]
 *   [[1,1000000000],[1,1000000000],[2,1]]           -> [0,2,1]
 *
 * Approaches:
 *   1. Scan for the best task each step   O(n^2) time, O(n) space
 *   2. Sort + min-heap  ⭐                O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Scan for the Best Task Each Step ----------
vector<int> getOrderScan(const vector<vector<int>>& tasks) {
    int n = tasks.size();
    vector<bool> done(n, false);
    vector<int> res;
    long long time = 0;
    while ((int)res.size() < n) {
        int best = -1;
        long long nextArrival = LLONG_MAX;
        for (int i = 0; i < n; i++) {
            if (done[i]) continue;
            if (tasks[i][0] <= time) {
                if (best == -1 || tasks[i][1] < tasks[best][1]) best = i;   // scanning in index order keeps ties smallest
            } else {
                nextArrival = min(nextArrival, (long long)tasks[i][0]);
            }
        }
        if (best == -1) { time = nextArrival; continue; }          // idle: jump
        done[best] = true;
        res.push_back(best);
        time += tasks[best][1];
    }
    return res;
}

// ---------- Approach 2: Sort + Min-heap ⭐ ----------
vector<int> getOrder(const vector<vector<int>>& tasks) {
    int n = tasks.size();
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return tasks[a][0] < tasks[b][0]; });
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> ready;   // (processing, index)
    vector<int> res;
    long long time = 0;                        // can exceed 2^31
    int i = 0;
    while ((int)res.size() < n) {
        if (ready.empty() && time < tasks[order[i]][0]) time = tasks[order[i]][0];   // idle: jump
        while (i < n && tasks[order[i]][0] <= time) {
            ready.push({tasks[order[i]][1], order[i]});
            i++;
        }
        auto [proc, idx] = ready.top();
        ready.pop();
        res.push_back(idx);
        time += proc;
    }
    return res;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<vector<vector<int>>> tests = {{{1, 2}, {2, 4}, {3, 2}, {4, 1}},
                                         {{7, 10}, {7, 12}, {7, 5}, {7, 4}, {7, 2}},
                                         {{5, 2}, {1, 1}},
                                         {{1, 1000000000}, {1, 1000000000}, {2, 1}}};
    for (auto& t : tests) {
        cout << "scan: " << str(getOrderScan(t)) << "\n";
        cout << "heap: " << str(getOrder(t)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - iota(order.begin(), order.end(), 0) fills 0..n-1; sort indices to keep original positions.
 * - greater<> on pair<int,int> makes a min-heap by (processing, index).
 * - long long clock: sums of 1e9 processing times overflow int.
 */
