/*
 * 0963. Minimum Area Rectangle II  |  Medium  |  Math & Geometry
 * Link: https://leetcode.com/problems/minimum-area-rectangle-ii/
 *
 * Problem: Minimum area of a rectangle (any orientation) with corners among the
 *          given distinct points; 0 if none. Printed with 5 decimals.
 *
 * Examples:
 *   [[1,2],[2,1],[1,0],[0,1]]                  -> 2.00000
 *   [[0,1],[2,1],[1,1],[1,0],[2,0]]            -> 1.00000
 *   [[0,3],[1,2],[3,1],[1,3],[2,1]]            -> 0.00000
 *   [[0,0],[0,1],[1,0],[1,1],[3,3]]            -> 1.00000
 *   [[1,0],[3,1],[2,3],[0,2],[5,5]]            -> 5.00000
 *   [[0,0]]                                    -> 0.00000
 *
 * Approaches:
 *   1. Fix a corner and a right angle   O(n^3) time, O(n) space
 *   2. Diagonal grouping  ⭐             O(n^2 + sum bucket^2) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using P = vector<int>;

double dist(const P& a, const P& b) { return hypot(double(a[0] - b[0]), double(a[1] - b[1])); }

// ---------- Approach 1: Fix a Corner and a Right Angle ----------
double minAreaFreeRectCorner(const vector<P>& pts) {
    set<pair<int, int>> have;
    for (auto& p : pts) have.insert({p[0], p[1]});
    int n = pts.size();
    double best = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = j + 1; k < n; k++) {
                if (i == j || i == k) continue;
                const P &p = pts[i], &q = pts[j], &r = pts[k];
                long long dot = 1LL * (q[0] - p[0]) * (r[0] - p[0]) + 1LL * (q[1] - p[1]) * (r[1] - p[1]);
                if (dot != 0) continue;                       // need a right angle at p
                if (!have.count({q[0] + r[0] - p[0], q[1] + r[1] - p[1]})) continue;   // fourth corner
                double area = dist(p, q) * dist(p, r);
                if (best == 0 || area < best) best = area;
            }
    return best;
}

// ---------- Approach 2: Diagonal Grouping ⭐ ----------
double minAreaFreeRect(const vector<P>& points) {
    map<tuple<int, int, long long>, vector<pair<int, int>>> buckets;   // (2·mid, len²) -> pairs
    int n = points.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            long long dx = points[i][0] - points[j][0], dy = points[i][1] - points[j][1];
            buckets[{points[i][0] + points[j][0], points[i][1] + points[j][1], dx * dx + dy * dy}].push_back({i, j});
        }
    double best = 0;
    for (auto& [key, prs] : buckets)
        for (size_t a = 0; a < prs.size(); a++)
            for (size_t b = a + 1; b < prs.size(); b++) {    // equal diagonals, shared midpoint
                const P& p1 = points[prs[a].first];
                double area = dist(p1, points[prs[b].first]) * dist(p1, points[prs[b].second]);
                if (best == 0 || area < best) best = area;
            }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<vector<P>> tests = {{{1, 2}, {2, 1}, {1, 0}, {0, 1}},
                               {{0, 1}, {2, 1}, {1, 1}, {1, 0}, {2, 0}},
                               {{0, 3}, {1, 2}, {3, 1}, {1, 3}, {2, 1}},
                               {{0, 0}, {0, 1}, {1, 0}, {1, 1}, {3, 3}},
                               {{1, 0}, {3, 1}, {2, 3}, {0, 2}, {5, 5}},
                               {{0, 0}}};
    cout << fixed << setprecision(5);
    for (auto& t : tests) {
        cout << "corner  : " << minAreaFreeRectCorner(t) << "\n";
        cout << "diagonal: " << minAreaFreeRect(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - map keyed by tuple<int,int,long long> groups pairs without writing a custom hash.
 * - hypot(dx, dy) computes sqrt(dx*dx + dy*dy) without intermediate overflow.
 * - 1LL * a * b forces 64-bit multiplication for the dot product.
 * - cout << fixed << setprecision(5) prints 2.00000.
 */
