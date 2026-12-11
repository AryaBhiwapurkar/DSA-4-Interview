/*
 * 0850. Rectangle Area II  |  Hard  |  Intervals
 * Link: https://leetcode.com/problems/rectangle-area-ii/
 *
 * Problem: Total area covered by the union of axis-aligned rectangles
 *          [x1, y1, x2, y2], modulo 1e9 + 7.
 *
 * Examples:
 *   [[0,0,2,2],[1,0,2,3],[1,0,3,1]]          -> 6
 *   [[0,0,1000000000,1000000000]]            -> 49
 *   [[0,0,1,1],[2,2,3,3]]                    -> 2
 *   [[0,0,3,3],[1,1,2,2]]                    -> 9
 *   [[0,0,0,5],[1,1,4,1]]                    -> 0
 *
 * Approaches:
 *   1. Coordinate compression grid            O(n^3) time, O(n^2) space
 *   2. Sweep line with merged y-intervals  ⭐ O(n^2 log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

// ---------- Approach 1: Coordinate Compression Grid ----------
int rectangleAreaGrid(const vector<vector<int>>& rects) {
    vector<int> xs, ys;
    for (auto& r : rects) xs.insert(xs.end(), {r[0], r[2]}), ys.insert(ys.end(), {r[1], r[3]});
    sort(xs.begin(), xs.end()), xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end()), ys.erase(unique(ys.begin(), ys.end()), ys.end());
    auto ix = [](const vector<int>& v, int x) { return int(lower_bound(v.begin(), v.end(), x) - v.begin()); };
    vector<vector<bool>> cov(xs.size(), vector<bool>(ys.size(), false));
    for (auto& r : rects)
        for (int i = ix(xs, r[0]); i < ix(xs, r[2]); i++)
            for (int j = ix(ys, r[1]); j < ix(ys, r[3]); j++) cov[i][j] = true;
    long long area = 0;
    for (size_t i = 0; i + 1 < xs.size(); i++)
        for (size_t j = 0; j + 1 < ys.size(); j++)
            if (cov[i][j]) area = (area + (long long)(xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j])) % MOD;
    return (int)area;
}

// ---------- Approach 2: Sweep Line with Merged y-Intervals ⭐ ----------
long long unionLength(vector<pair<int, int>> iv) {   // Merge Intervals on the active set
    sort(iv.begin(), iv.end());
    long long total = 0;
    int curStart = -1, curEnd = -1;
    for (auto [a, b] : iv) {
        if (a > curEnd) { total += curEnd - curStart; curStart = a; curEnd = b; }
        else curEnd = max(curEnd, b);
    }
    return total + (curEnd - curStart);
}

int rectangleArea(const vector<vector<int>>& rectangles) {
    vector<tuple<int, int, int, int>> events;   // (x, 0 enter / 1 leave, y1, y2): enters sort first on ties
    for (auto& r : rectangles) {
        events.push_back({r[0], 0, r[1], r[3]});
        events.push_back({r[2], 1, r[1], r[3]});
    }
    sort(events.begin(), events.end());
    vector<pair<int, int>> active;
    long long area = 0;
    int prevX = get<0>(events[0]);
    for (auto [x, type, y1, y2] : events) {
        area = (area + (long long)(x - prevX) * unionLength(active)) % MOD;   // strip ending at x first
        if (type == 0) active.push_back({y1, y2});
        else active.erase(find(active.begin(), active.end(), make_pair(y1, y2)));   // remove one copy
        prevX = x;
    }
    return (int)area;
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{0, 0, 2, 2}, {1, 0, 2, 3}, {1, 0, 3, 1}},
                                         {{0, 0, 1000000000, 1000000000}},
                                         {{0, 0, 1, 1}, {2, 2, 3, 3}},
                                         {{0, 0, 3, 3}, {1, 1, 2, 2}},
                                         {{0, 0, 0, 5}, {1, 1, 4, 1}}};
    for (auto& t : tests) {
        cout << "grid : " << rectangleAreaGrid(t) << "\n";
        cout << "sweep: " << rectangleArea(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - sort + unique + erase deduplicates coordinates for compression.
 * - (long long)(x - prevX) * len widens before multiplying; 1e9 * 1e9 overflows int.
 * - active.erase(find(...)) removes exactly one matching element from a vector.
 * - 1'000'000'007 uses C++14 digit separators for readability.
 */
