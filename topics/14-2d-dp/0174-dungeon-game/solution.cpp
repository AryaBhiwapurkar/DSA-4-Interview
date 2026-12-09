/*
 * 0174. Dungeon Game  |  Hard  |  2-D DP
 * Link: https://leetcode.com/problems/dungeon-game/
 *
 * Problem: Min starting health so a knight going right/down from top-left to
 *          bottom-right keeps health >= 1 at every cell.
 *
 * Examples:
 *   [[-2,-3,3],[-5,-10,1],[10,30,-5]]   -> 7
 *   [[0]]                               -> 1
 *   [[-5]]                              -> 6
 *   [[100]]                             -> 1
 *   [[1,-3,3],[0,-2,0],[-3,-3,-3]]      -> 3
 *
 * Approaches:
 *   1. Binary search on start health + forward check   O(mn log S) time, O(mn) space
 *   2. Backward DP, one row  ⭐                         O(mn) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Binary Search + Forward Check ----------
bool survives(const Grid& d, int h) {
    int m = d.size(), n = d[0].size();
    vector<vector<int>> best(m, vector<int>(n, INT_MIN));   // max health on arrival, alive
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            int in = (r == 0 && c == 0) ? h : max(r ? best[r - 1][c] : INT_MIN, c ? best[r][c - 1] : INT_MIN);
            if (in == INT_MIN) continue;                        // unreachable alive
            int out = in + d[r][c];
            if (out >= 1) best[r][c] = out;
        }
    return best[m - 1][n - 1] != INT_MIN;
}
int calculateMinimumHPBinary(const Grid& d) {
    int lo = 1, hi = 1;
    while (!survives(d, hi)) hi *= 2;                         // grow until feasible
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (survives(d, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// ---------- Approach 2: Backward DP, One Row ⭐ ----------
int calculateMinimumHP(const Grid& dungeon) {
    int m = dungeon.size(), n = dungeon[0].size();
    vector<int> need(n + 1, INT_MAX);                         // need[c] for the row below
    need[n - 1] = 1;                                          // virtual cell under the goal
    for (int r = m - 1; r >= 0; r--) {
        for (int c = n - 1; c >= 0; c--) {
            int next = min(need[c], need[c + 1]);            // down (old row), right (new row)
            need[c] = max(1, next - dungeon[r][c]);           // surplus from potions is capped at 1
        }
    }
    return need[0];
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{-2, -3, 3}, {-5, -10, 1}, {10, 30, -5}}, {{0}}, {{-5}}, {{100}}, {{1, -3, 3}, {0, -2, 0}, {-3, -3, -3}}};
    for (auto& g : tests) {
        cout << "binary  : " << calculateMinimumHPBinary(g) << "\n";
        cout << "backward: " << calculateMinimumHP(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - need has n + 1 slots so need[c + 1] at the right edge is a safe INT_MAX sentinel.
 * - INT_MAX - value can't overflow here because min() picks a finite neighbour first.
 * - Exponential search (hi *= 2) finds an upper bound before the binary search.
 */
