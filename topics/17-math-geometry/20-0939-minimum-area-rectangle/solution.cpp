/*
 * 0939. Minimum Area Rectangle  |  Medium  |  Math & Geometry
 * Link: https://leetcode.com/problems/minimum-area-rectangle/
 *
 * Problem: Min area of an axis-aligned rectangle with all 4 corners in the point set; 0 if none.
 *
 * Examples:
 *   [[1,1],[1,3],[3,1],[3,3],[2,2]]             -> 4
 *   [[1,1],[1,3],[3,1],[3,3],[4,1],[4,3]]       -> 2
 *   [[1,1],[2,2],[3,3]]                         -> 0
 *   [[0,0],[0,5],[7,0],[7,5],[0,2],[7,2]]       -> 14
 *
 * Approaches:
 *   1. Diagonal pairs + point set  ⭐                  O(n^2) time, O(n) space   <- go-to
 *   2. Group by column, last x per y-pair             O(sum k^2) time, O(n^2) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Diagonal Pairs + Point Set ⭐ ----------
int minAreaRect(const vector<vector<int>>& points) {
    auto key = [](int x, int y) { return (long long)x * 40001 + y; };   // coords <= 4e4: no collisions
    unordered_set<long long> pts;
    for (auto& p : points) pts.insert(key(p[0], p[1]));
    int best = INT_MAX, n = points.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int x1 = points[i][0], y1 = points[i][1], x2 = points[j][0], y2 = points[j][1];
            if (x1 == x2 || y1 == y2) continue;             // a side, not a diagonal
            if (pts.count(key(x1, y2)) && pts.count(key(x2, y1)))
                best = min(best, abs(x1 - x2) * abs(y1 - y2));
        }
    return best == INT_MAX ? 0 : best;
}

// ---------- Approach 2: Group by Column, Last x per y-pair ----------
int minAreaRectColumns(const vector<vector<int>>& points) {
    map<int, vector<int>> cols;                          // x -> ys, x ascending
    for (auto& p : points) cols[p[0]].push_back(p[1]);
    map<pair<int, int>, int> last;                       // (y1, y2) -> last x where both appeared
    int best = INT_MAX;
    for (auto& [x, ys] : cols) {
        sort(ys.begin(), ys.end());
        for (size_t i = 0; i < ys.size(); i++)
            for (size_t j = i + 1; j < ys.size(); j++) {
                pair<int, int> yp = {ys[i], ys[j]};
                auto it = last.find(yp);
                if (it != last.end()) best = min(best, (x - it->second) * (ys[j] - ys[i]));
                last[yp] = x;                            // nearest earlier column gives the narrowest width
            }
    }
    return best == INT_MAX ? 0 : best;
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{1, 1}, {1, 3}, {3, 1}, {3, 3}, {2, 2}},
                                         {{1, 1}, {1, 3}, {3, 1}, {3, 3}, {4, 1}, {4, 3}},
                                         {{1, 1}, {2, 2}, {3, 3}},
                                         {{0, 0}, {0, 5}, {7, 0}, {7, 5}, {0, 2}, {7, 2}}};
    for (auto& p : tests) {
        cout << "diagonal: " << minAreaRect(p) << "\n";
        cout << "columns : " << minAreaRectColumns(p) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Encode a point as (long long)x * 40001 + y to use unordered_set<long long>.
 * - map<int, vector<int>> iterates keys in ascending order (columns left to right).
 * - map<pair<int,int>, int> works out of the box; unordered_map<pair> needs a custom hash.
 */
