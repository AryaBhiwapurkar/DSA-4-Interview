/*
 * 1094. Car Pooling  |  Medium  |  Intervals
 * Link: https://leetcode.com/problems/car-pooling/
 *
 * Problem: Trips [num, from, to] on an eastbound car; can it serve all of them
 *          without exceeding capacity? Passengers leave at `to`.
 *
 * Examples:
 *   [[2,1,5],[3,3,7]], cap=4             -> false
 *   [[2,1,5],[3,3,7]], cap=5             -> true
 *   [[2,1,5],[3,5,7]], cap=3             -> true    (drop-off before pick-up at 5)
 *   [[3,2,7],[3,7,9],[8,3,9]], cap=11    -> true
 *
 * Approaches:
 *   1. Simulate every location     O(n * L) time, O(L) space
 *   2. Sorted events               O(n log n) time, O(n) space
 *   3. Difference array  ⭐        O(n + L) time, O(L) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Simulate Every Location ----------
bool carPoolingSimulate(const vector<vector<int>>& trips, int capacity) {
    vector<int> load(1001, 0);
    for (auto& t : trips)
        for (int x = t[1]; x < t[2]; x++)      // half-open [from, to)
            if ((load[x] += t[0]) > capacity) return false;
    return true;
}

// ---------- Approach 2: Sorted Events ----------
bool carPoolingEvents(const vector<vector<int>>& trips, int capacity) {
    vector<pair<int, int>> ev;                 // (position, change)
    for (auto& t : trips) {
        ev.push_back({t[1], t[0]});
        ev.push_back({t[2], -t[0]});
    }
    sort(ev.begin(), ev.end());                // ties: negative change (drop-off) sorts first
    int load = 0;
    for (auto [pos, d] : ev)
        if ((load += d) > capacity) return false;
    return true;
}

// ---------- Approach 3: Difference Array ⭐ ----------
bool carPooling(const vector<vector<int>>& trips, int capacity) {
    vector<int> delta(1001, 0);
    for (auto& t : trips) {
        delta[t[1]] += t[0];                   // pick up
        delta[t[2]] -= t[0];                   // drop off
    }
    int load = 0;
    for (int d : delta)
        if ((load += d) > capacity) return false;   // running sum = people on board
    return true;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<vector<int>>, int>> tests = {{{{2, 1, 5}, {3, 3, 7}}, 4},
                                                    {{{2, 1, 5}, {3, 3, 7}}, 5},
                                                    {{{2, 1, 5}, {3, 5, 7}}, 3},
                                                    {{{3, 2, 7}, {3, 7, 9}, {8, 3, 9}}, 11}};
    cout << boolalpha;
    for (auto& [t, c] : tests) {
        cout << "simulate: " << carPoolingSimulate(t, c) << "\n";
        cout << "events  : " << carPoolingEvents(t, c) << "\n";
        cout << "diff    : " << carPooling(t, c) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - if ((load += d) > cap) updates and tests in one expression (note the parentheses).
 * - Sorting pair<int,int> breaks position ties by the second value, so -num comes before +num.
 * - vector<int>(1001, 0) covers locations 0..1000 inclusive.
 */
