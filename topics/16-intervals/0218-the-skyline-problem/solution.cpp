/*
 * 0218. The Skyline Problem  |  Hard  |  Intervals
 * Link: https://leetcode.com/problems/the-skyline-problem/
 *
 * Problem: Buildings [left, right, height]; return the outline's key points
 *          [x, h] where the height changes.
 *
 * Examples:
 *   [[2,9,10],[3,7,15],[5,12,12],[15,20,10],[19,24,8]]
 *                         -> [[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]
 *   [[0,2,3],[2,5,3]]     -> [[0,3],[5,0]]
 *   [[1,2,1],[1,2,2],[1,2,3]]   -> [[1,3],[2,0]]
 *   [[1,5,3],[2,4,1]]     -> [[1,3],[5,0]]
 *
 * Approaches:
 *   1. Height at every edge, brute force        O(n^2) time, O(n) space
 *   2. Sweep + max-heap with lazy removal  ⭐   O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Points = vector<vector<int>>;

vector<int> edges(const Points& b) {           // every left and right edge, sorted, unique
    vector<int> xs;
    for (auto& t : b) { xs.push_back(t[0]); xs.push_back(t[1]); }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    return xs;
}

// ---------- Approach 1: Height at Every Edge, Brute Force ----------
Points getSkylineBrute(const Points& buildings) {
    Points res;
    for (int x : edges(buildings)) {
        int h = 0;
        for (auto& b : buildings)
            if (b[0] <= x && x < b[1]) h = max(h, b[2]);   // right edge not included
        if (res.empty() || res.back()[1] != h) res.push_back({x, h});
    }
    return res;
}

// ---------- Approach 2: Sweep + Max-heap with Lazy Removal ⭐ ----------
Points getSkyline(const Points& buildings) {
    Points res;
    priority_queue<pair<int, int>> pq;         // (height, right), tallest on top
    size_t i = 0;                              // next building to push (input sorted by left)
    for (int x : edges(buildings)) {
        while (i < buildings.size() && buildings[i][0] <= x) {   // all starts at x before reading top
            pq.push({buildings[i][2], buildings[i][1]});
            i++;
        }
        while (!pq.empty() && pq.top().second <= x) pq.pop();  // ended: lazy removal from the top
        int h = pq.empty() ? 0 : pq.top().first;
        if (res.empty() || res.back()[1] != h) res.push_back({x, h});   // only on change
    }
    return res;
}

// ---------- Driver ----------
string str(const Points& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ",[" : "[") + to_string(v[i][0]) + "," + to_string(v[i][1]) + "]";
    return s + "]";
}

int main() {
    vector<Points> tests = {{{2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8}},
                            {{0, 2, 3}, {2, 5, 3}},
                            {{1, 2, 1}, {1, 2, 2}, {1, 2, 3}},
                            {{1, 5, 3}, {2, 4, 1}}};
    for (auto& b : tests) {
        cout << "brute: " << str(getSkylineBrute(b)) << "\n";
        cout << "heap : " << str(getSkyline(b)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - sort + erase(unique(...)) leaves the distinct sorted x values.
 * - priority_queue<pair<int,int>> is a max-heap on the first field (height).
 * - Lazy removal: stale entries stay in the heap until they surface at the top.
 */
