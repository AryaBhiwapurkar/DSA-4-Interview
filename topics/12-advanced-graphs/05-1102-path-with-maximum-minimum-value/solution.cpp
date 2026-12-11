/*
 * 1102. Path With Maximum Minimum Value  |  Medium  |  Advanced Graphs  (Premium)
 * Link: https://leetcode.com/problems/path-with-maximum-minimum-value/
 *
 * Problem: Max over paths (top-left -> bottom-right, 4-dir) of the min cell value.
 *
 * Examples:
 *   [[5,4,5],[1,2,6],[7,4,6]]                                               -> 4
 *   [[2,2,1,2,2,2],[1,2,2,2,1,2]]                                           -> 2
 *   [[3,4,6,3,4],[0,2,1,1,7],[8,8,3,2,7],[3,2,4,9,8],[4,1,2,0,0],[4,6,5,4,3]] -> 3
 *   [[3,1],[4,2]]                                                           -> 2
 *   [[7]]                                                                   -> 7
 *
 * Approaches:
 *   1. Binary search on the score + BFS   O(mn log V) time, O(mn) space
 *   2. Max-heap Dijkstra  ⭐              O(mn log mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: Binary Search on the Score + BFS ----------
bool reachable(const Grid& g, int t) {           // can we cross using only cells >= t?
    int m = g.size(), n = g[0].size();
    if (g[0][0] < t) return false;
    vector<vector<bool>> seen(m, vector<bool>(n, false));
    queue<pair<int, int>> q;
    q.push({0, 0});
    seen[0][0] = true;
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        if (r == m - 1 && c == n - 1) return true;
        for (int k = 0; k < 4; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (nr < 0 || nc < 0 || nr >= m || nc >= n || seen[nr][nc] || g[nr][nc] < t) continue;
            seen[nr][nc] = true;
            q.push({nr, nc});
        }
    }
    return false;
}

int maximumMinimumPathBinary(const Grid& g) {
    int lo = 0, hi = min(g[0][0], g.back().back());   // answer can't beat either endpoint
    while (lo < hi) {                                  // largest feasible threshold
        int mid = lo + (hi - lo + 1) / 2;
        if (reachable(g, mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// ---------- Approach 2: Max-heap Dijkstra ⭐ ----------
int maximumMinimumPath(const Grid& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> best(m, vector<int>(n, -1));
    priority_queue<tuple<int, int, int>> pq;         // max-heap on score
    best[0][0] = grid[0][0];
    pq.push({grid[0][0], 0, 0});
    while (!pq.empty()) {
        auto [s, r, c] = pq.top();
        pq.pop();
        if (r == m - 1 && c == n - 1) return s;       // first pop of the target is optimal
        if (s < best[r][c]) continue;                 // stale entry
        for (int k = 0; k < 4; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
            int ns = min(s, grid[nr][nc]);            // bottleneck never increases
            if (ns > best[nr][nc]) {
                best[nr][nc] = ns;
                pq.push({ns, nr, nc});
            }
        }
    }
    return -1;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{5, 4, 5}, {1, 2, 6}, {7, 4, 6}},
                          {{2, 2, 1, 2, 2, 2}, {1, 2, 2, 2, 1, 2}},
                          {{3, 4, 6, 3, 4}, {0, 2, 1, 1, 7}, {8, 8, 3, 2, 7}, {3, 2, 4, 9, 8}, {4, 1, 2, 0, 0}, {4, 6, 5, 4, 3}},
                          {{3, 1}, {4, 2}},
                          {{7}}};
    for (auto& g : tests) {
        cout << "binary  : " << maximumMinimumPathBinary(g) << "\n";
        cout << "dijkstra: " << maximumMinimumPath(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<tuple<int,int,int>> is a max-heap ordered by the first element.
 * - Binary search for the LARGEST feasible value uses mid = lo + (hi - lo + 1) / 2 to avoid looping.
 * - g.back().back() is the bottom-right cell.
 */
