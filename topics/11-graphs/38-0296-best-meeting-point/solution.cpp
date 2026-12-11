/*
 * 0296. Best Meeting Point  |  Hard  |  Graphs  (Premium)
 * Link: https://leetcode.com/problems/best-meeting-point/
 *
 * Problem: 1s are friends' homes. Min total Manhattan distance to one meeting cell.
 *
 * Examples:
 *   [[1,0,0,0,1],[0,0,0,0,0],[0,0,1,0,0]]   -> 6
 *   [[1,1]]                                 -> 1
 *   [[1,0,1,0,1]]                           -> 4
 *   [[0,1],[1,0],[0,1]]                     -> 3
 *
 * Approaches:
 *   1. Try every cell          O(mn * k) time, O(k) space
 *   2. Medians per axis  ⭐    O(mn) time, O(k) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Try Every Cell ----------
int minTotalDistanceBrute(const Grid& g) {
    vector<pair<int, int>> homes;
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++)
            if (g[r][c]) homes.push_back({r, c});
    int best = INT_MAX;
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++) {
            int sum = 0;
            for (auto [hr, hc] : homes) sum += abs(hr - r) + abs(hc - c);
            best = min(best, sum);
        }
    return best;
}

// ---------- Approach 2: Medians per Axis ⭐ ----------
int spread(const vector<int>& a) {            // sum of |a[i] - median| via outer pairs
    int s = 0;
    for (int i = 0, j = (int)a.size() - 1; i < j; i++, j--) s += a[j] - a[i];
    return s;
}

int minTotalDistance(const Grid& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<int> rows, cols;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (grid[r][c]) rows.push_back(r);    // row-major scan: rows come out sorted
    for (int c = 0; c < n; c++)
        for (int r = 0; r < m; r++)
            if (grid[r][c]) cols.push_back(c);    // column-major scan: cols come out sorted
    return spread(rows) + spread(cols);           // axes are independent
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 0, 0, 0, 1}, {0, 0, 0, 0, 0}, {0, 0, 1, 0, 0}}, {{1, 1}}, {{1, 0, 1, 0, 1}}, {{0, 1}, {1, 0}, {0, 1}}};
    for (auto& g : tests) {
        cout << "brute  : " << minTotalDistanceBrute(g) << "\n";
        cout << "medians: " << minTotalDistance(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - for (int i = 0, j = n - 1; i < j; i++, j--) declares and steps two indices together.
 * - Scanning column-major (c outer, r inner) yields sorted column indices without sort().
 * - for (auto [hr, hc] : homes) unpacks pairs by value.
 */
