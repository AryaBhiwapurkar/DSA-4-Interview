/*
 * 1568. Minimum Number of Days to Disconnect Island  |  Hard  |  Advanced Graphs
 * Link: https://leetcode.com/problems/minimum-number-of-days-to-disconnect-island/
 *
 * Problem: Each day turn one land cell to water. Min days until the grid does
 *          not have exactly one island (4-directional).
 *
 * Examples:
 *   [[0,1,1,0],[0,1,1,0],[0,0,0,0]]                        -> 2
 *   [[1,1]]                                                -> 2
 *   [[1]]                                                  -> 1
 *   [[0,0]]                                                -> 0
 *   [[1,0,1]]                                              -> 0
 *   [[1,1,1]]                                              -> 1
 *   [[1,1,1],[1,0,1],[1,1,1]]                              -> 2
 *   [[1,1,0,1,1],[1,1,1,1,1],[1,1,0,1,1],[1,1,0,1,1]]      -> 1
 *
 * Approaches:
 *   1. Try removing each land cell  ⭐     O((mn)^2) time, O(mn) space   <- go-to
 *   2. Articulation points (Tarjan)       O(mn) time, O(mn) space
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

int countIslands(const Grid& g) {
    int m = g.size(), n = g[0].size(), count = 0;
    vector<vector<bool>> seen(m, vector<bool>(n, false));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (!g[r][c] || seen[r][c]) continue;
            count++;
            vector<pair<int, int>> st = {{r, c}};          // iterative flood fill
            seen[r][c] = true;
            while (!st.empty()) {
                auto [x, y] = st.back();
                st.pop_back();
                for (int k = 0; k < 4; k++) {
                    int nx = x + DR[k], ny = y + DC[k];
                    if (nx < 0 || ny < 0 || nx >= m || ny >= n || !g[nx][ny] || seen[nx][ny]) continue;
                    seen[nx][ny] = true;
                    st.push_back({nx, ny});
                }
            }
        }
    return count;
}

// ---------- Approach 1: Try Removing Each Land Cell ⭐ ----------
int minDays(Grid grid) {                                     // by value: we modify a copy
    if (countIslands(grid) != 1) return 0;
    for (auto& row : grid)
        for (int& cell : row) {
            if (!cell) continue;
            cell = 0;
            bool broken = countIslands(grid) != 1;
            cell = 1;                                        // restore
            if (broken) return 1;
        }
    return 2;                                                // the answer is never more than 2
}

// ---------- Approach 2: Articulation Points (Tarjan) ----------
int minDaysTarjan(const Grid& g) {
    if (countIslands(g) != 1) return 0;
    int m = g.size(), n = g[0].size(), land = 0, start = -1;
    for (int i = 0; i < m * n; i++)
        if (g[i / n][i % n]) { land++; start = i; }
    if (land == 1) return 1;                                 // removing it leaves zero islands
    vector<int> disc(m * n, -1), low(m * n, 0);
    int timer = 0;
    bool cut = false;
    function<void(int, int)> dfs = [&](int u, int parent) {
        disc[u] = low[u] = timer++;
        int children = 0;
        for (int k = 0; k < 4; k++) {
            int r = u / n + DR[k], c = u % n + DC[k];
            if (r < 0 || c < 0 || r >= m || c >= n || !g[r][c]) continue;
            int v = r * n + c;
            if (v == parent) continue;
            if (disc[v] == -1) {
                children++;
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                if (parent != -1 && low[v] >= disc[u]) cut = true;   // v's subtree can't bypass u
            } else {
                low[u] = min(low[u], disc[v]);                         // back edge
            }
        }
        if (parent == -1 && children > 1) cut = true;                  // root rule
    };
    dfs(start, -1);
    return cut ? 1 : 2;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
                          {{1, 1}},
                          {{1}},
                          {{0, 0}},
                          {{1, 0, 1}},
                          {{1, 1, 1}},
                          {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}},
                          {{1, 1, 0, 1, 1}, {1, 1, 1, 1, 1}, {1, 1, 0, 1, 1}, {1, 1, 0, 1, 1}}};
    for (auto& g : tests) {
        cout << "tryEach: " << minDays(g) << "\n";
        cout << "tarjan : " << minDaysTarjan(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Passing Grid by value gives a private copy that the function may modify.
 * - for (int& cell : row) edits the grid in place through a reference.
 * - A cell (r, c) becomes node r * n + c; u / n and u % n recover it.
 */
