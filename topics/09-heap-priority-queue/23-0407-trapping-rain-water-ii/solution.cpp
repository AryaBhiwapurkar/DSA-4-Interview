/*
 * 0407. Trapping Rain Water II  |  Hard  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/trapping-rain-water-ii/
 *
 * Problem: Water trapped on an m x n height grid (water spills off the border).
 *
 * Examples:
 *   [[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]                         -> 4
 *   [[3,3,3,3,3],[3,2,2,2,3],[3,2,1,2,3],[3,2,2,2,3],[3,3,3,3,3]]       -> 10
 *   [[5,5,5,5],[5,1,1,5],[5,1,5,5],[5,2,5,8]]                           -> 3
 *   [[1,1],[1,1]]                                                       -> 0
 *
 * Approaches:
 *   1. Iterative relaxation           O((mn)^2) worst time, O(mn) space
 *   2. Min-heap from the border  ⭐   O(mn log mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: Iterative Relaxation ----------
int trapRainWaterRelax(const vector<vector<int>>& h) {
    int m = h.size(), n = h[0].size();
    vector<vector<int>> level(m, vector<int>(n, INT_MAX));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (r == 0 || c == 0 || r == m - 1 || c == n - 1) level[r][c] = h[r][c];   // border can't hold water
    bool changed = true;
    while (changed) {
        changed = false;
        for (int r = 1; r < m - 1; r++)
            for (int c = 1; c < n - 1; c++) {
                int lowest = INT_MAX;
                for (int d = 0; d < 4; d++) lowest = min(lowest, level[r + DR[d]][c + DC[d]]);
                int nl = max(h[r][c], lowest);     // spill over the lowest neighbour level
                if (nl < level[r][c]) { level[r][c] = nl; changed = true; }
            }
    }
    int water = 0;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) water += level[r][c] - h[r][c];
    return water;
}

// ---------- Approach 2: Min-heap from the Border ⭐ ----------
int trapRainWater(const vector<vector<int>>& h) {
    int m = h.size(), n = h[0].size();
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;   // (level, r, c)
    vector<vector<bool>> seen(m, vector<bool>(n, false));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (r == 0 || c == 0 || r == m - 1 || c == n - 1) {
                pq.push({h[r][c], r, c});
                seen[r][c] = true;
            }
    int water = 0;
    while (!pq.empty()) {
        auto [lvl, r, c] = pq.top();
        pq.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nc < 0 || nr >= m || nc >= n || seen[nr][nc]) continue;
            seen[nr][nc] = true;                   // mark on push: each cell handled once
            water += max(0, lvl - h[nr][nc]);      // lowest exit is lvl
            pq.push({max(lvl, h[nr][nc]), nr, nc});   // filled cell acts as a wall at the water level
        }
    }
    return water;
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{1, 4, 3, 1, 3, 2}, {3, 2, 1, 3, 2, 4}, {2, 3, 3, 2, 3, 1}},
                                         {{3, 3, 3, 3, 3}, {3, 2, 2, 2, 3}, {3, 2, 1, 2, 3}, {3, 2, 2, 2, 3}, {3, 3, 3, 3, 3}},
                                         {{5, 5, 5, 5}, {5, 1, 1, 5}, {5, 1, 5, 5}, {5, 2, 5, 8}},
                                         {{1, 1}, {1, 1}}};
    for (auto& g : tests) {
        cout << "relax: " << trapRainWaterRelax(g) << "\n";
        cout << "heap : " << trapRainWater(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - const int DR[] / DC[] direction arrays keep the neighbour loop short.
 * - tuple<int,int,int> + greater<> is a min-heap by level.
 * - vector<vector<bool>> seen(m, vector<bool>(n, false)) for a 2-D visited grid.
 */
