/*
 * 1020. Number of Enclaves  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/number-of-enclaves/
 *
 * Problem: Count land cells that cannot reach the grid border through land.
 *
 * Examples:
 *   [[0,0,0,0],[1,0,1,0],[0,1,1,0],[0,0,0,0]]   -> 3
 *   [[0,1,1,0],[0,0,1,0],[0,0,1,0],[0,0,0,0]]   -> 0
 *   [[1,1,1],[1,0,1],[1,1,1]]                   -> 0
 *   [[0,0,0],[0,1,0],[0,0,0]]                   -> 1
 *
 * Approaches:
 *   1. Flood each island, check border   O(mn) time, O(mn) space
 *   2. Flood from the border  ⭐         O(mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: Flood Each Island, Check Border ----------
int numEnclavesPerIsland(Grid g) {
    int m = g.size(), n = g[0].size(), total = 0;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 1) continue;
            int size = 0;
            bool touches = false;
            vector<pair<int, int>> st = {{r, c}};
            g[r][c] = 2;                       // visited
            while (!st.empty()) {
                auto [x, y] = st.back();
                st.pop_back();
                size++;
                if (x == 0 || y == 0 || x == m - 1 || y == n - 1) touches = true;
                for (int k = 0; k < 4; k++) {
                    int nx = x + DR[k], ny = y + DC[k];
                    if (nx < 0 || ny < 0 || nx >= m || ny >= n || g[nx][ny] != 1) continue;
                    g[nx][ny] = 2;
                    st.push_back({nx, ny});
                }
            }
            if (!touches) total += size;
        }
    return total;
}

// ---------- Approach 2: Flood from the Border ⭐ ----------
int numEnclaves(Grid g) {
    int m = g.size(), n = g[0].size();
    vector<pair<int, int>> st;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if ((r == 0 || c == 0 || r == m - 1 || c == n - 1) && g[r][c] == 1) {
                g[r][c] = 0;                   // border land escapes: sink it
                st.push_back({r, c});
            }
    while (!st.empty()) {                      // sink everything connected to the border
        auto [x, y] = st.back();
        st.pop_back();
        for (int k = 0; k < 4; k++) {
            int nx = x + DR[k], ny = y + DC[k];
            if (nx < 0 || ny < 0 || nx >= m || ny >= n || g[nx][ny] != 1) continue;
            g[nx][ny] = 0;
            st.push_back({nx, ny});
        }
    }
    int left = 0;
    for (auto& row : g) left += accumulate(row.begin(), row.end(), 0);
    return left;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{0, 0, 0, 0}, {1, 0, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
                          {{0, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
                          {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}},
                          {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}};
    for (auto& g : tests) {
        cout << "perIsland: " << numEnclavesPerIsland(g) << "\n";
        cout << "border   : " << numEnclaves(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Passing Grid by value gives each approach its own copy to mutate.
 * - Seed the stack with all border sources, then run one flood (multi-source DFS).
 * - accumulate(row.begin(), row.end(), 0) sums the remaining 1s in a row.
 */
