/*
 * 0694. Number of Distinct Islands  |  Medium  |  Graphs  (Premium)
 * Link: https://leetcode.com/problems/number-of-distinct-islands/
 *
 * Problem: Count islands with distinct shapes (translation only, no rotation/reflection).
 *
 * Examples:
 *   [[1,1,0,0,0],[1,1,0,0,0],[0,0,0,1,1],[0,0,0,1,1]]   -> 1
 *   [[1,1,0,1,1],[1,0,0,0,0],[0,0,0,0,1],[1,1,0,1,1]]   -> 3
 *   [[1,0,1],[1,0,1]]                                   -> 1
 *   [[1,1,0,1,0],[0,1,0,1,1]]                           -> 2   (mirror images differ)
 *   [[0,0],[0,0]]                                       -> 0
 *
 * Approaches:
 *   1. DFS path signature                      O(mn) time, O(mn) space
 *   2. Relative coordinates in a set  ⭐       O(mn log mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};
const char DIR[] = {'d', 'u', 'r', 'l'};

// ---------- Approach 1: DFS Path Signature ----------
void walk(Grid& g, int r, int c, string& sig) {
    g[r][c] = 0;
    for (int k = 0; k < 4; k++) {
        int nr = r + DR[k], nc = c + DC[k];
        if (nr < 0 || nc < 0 || nr >= (int)g.size() || nc >= (int)g[0].size() || g[nr][nc] != 1) continue;
        sig += DIR[k];
        walk(g, nr, nc, sig);
    }
    sig += 'b';                                 // "back" marker keeps different shapes apart
}

int numDistinctIslandsSignature(Grid g) {
    set<string> shapes;
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++)
            if (g[r][c] == 1) {
                string sig = "o";
                walk(g, r, c, sig);
                shapes.insert(sig);
            }
    return shapes.size();
}

// ---------- Approach 2: Relative Coordinates in a Set ⭐ ----------
int numDistinctIslands(Grid grid) {
    int m = grid.size(), n = grid[0].size();
    set<vector<pair<int, int>>> shapes;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != 1) continue;
            vector<pair<int, int>> cells;
            vector<pair<int, int>> st = {{r, c}};
            grid[r][c] = 0;
            while (!st.empty()) {
                auto [x, y] = st.back();
                st.pop_back();
                cells.push_back({x - r, y - c});        // offset from the anchor (first in scan order)
                for (int k = 0; k < 4; k++) {
                    int nx = x + DR[k], ny = y + DC[k];
                    if (nx < 0 || ny < 0 || nx >= m || ny >= n || grid[nx][ny] != 1) continue;
                    grid[nx][ny] = 0;
                    st.push_back({nx, ny});
                }
            }
            sort(cells.begin(), cells.end());         // visit order may differ; sorted form is canonical
            shapes.insert(cells);
        }
    return shapes.size();
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 1, 0, 0, 0}, {1, 1, 0, 0, 0}, {0, 0, 0, 1, 1}, {0, 0, 0, 1, 1}},
                          {{1, 1, 0, 1, 1}, {1, 0, 0, 0, 0}, {0, 0, 0, 0, 1}, {1, 1, 0, 1, 1}},
                          {{1, 0, 1}, {1, 0, 1}},
                          {{1, 1, 0, 1, 0}, {0, 1, 0, 1, 1}},
                          {{0, 0}, {0, 0}}};
    for (auto& g : tests) {
        cout << "signature: " << numDistinctIslandsSignature(g) << "\n";
        cout << "relative : " << numDistinctIslands(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - set<vector<pair<int,int>>> works directly: vector and pair already define operator<.
 * - Passing Grid by value (Grid g) gives each approach its own copy to mark visited.
 * - auto [x, y] = st.back(); unpacks a pair (C++17 structured binding).
 */
