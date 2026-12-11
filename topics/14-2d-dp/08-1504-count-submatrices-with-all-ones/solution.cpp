/*
 * 1504. Count Submatrices With All Ones  |  Medium  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/count-submatrices-with-all-ones/
 *
 * Problem: Count the submatrices of a binary matrix that contain only 1s.
 *
 * Examples:
 *   [[1,0,1],[1,1,0],[1,1,0]]               -> 13
 *   [[0,1,1,0],[0,1,1,1],[1,1,1,0]]         -> 24
 *   [[1,1],[1,1]]                           -> 9
 *   [[0]]                                   -> 0
 *   [[1,1,1]]                               -> 6
 *
 * Approaches:
 *   1. Enumerate rectangles + 2-D prefix sums   O(m^2 n^2) time, O(mn) space
 *   2. Heights + walk left  ⭐                  O(m n^2) time, O(n) space   <- go-to
 *   3. Heights + monotonic stack               O(mn) time, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Enumerate Rectangles + 2-D Prefix Sums ----------
int numSubmatBrute(const Grid& g) {
    int m = g.size(), n = g[0].size(), cnt = 0;
    vector<vector<int>> P(m + 1, vector<int>(n + 1, 0));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) P[r + 1][c + 1] = g[r][c] + P[r][c + 1] + P[r + 1][c] - P[r][c];
    for (int r1 = 0; r1 < m; r1++)
        for (int c1 = 0; c1 < n; c1++)
            for (int r2 = r1; r2 < m; r2++)
                for (int c2 = c1; c2 < n; c2++) {
                    int s = P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1];
                    if (s == (r2 - r1 + 1) * (c2 - c1 + 1)) cnt++;   // all cells are 1
                }
    return cnt;
}

// ---------- Approach 2: Heights + Walk Left ⭐ ----------
int numSubmat(const Grid& mat) {
    int n = mat[0].size(), total = 0;
    vector<int> h(n, 0);
    for (auto& row : mat) {
        for (int c = 0; c < n; c++) h[c] = row[c] ? h[c] + 1 : 0;   // consecutive 1s ending here
        for (int c = 0; c < n; c++) {
            int minH = INT_MAX;
            for (int k = c; k >= 0 && h[k] > 0; k--) {             // left edge k, bottom-right (row, c)
                minH = min(minH, h[k]);
                total += minH;                                     // one rectangle per possible height
            }
        }
    }
    return total;
}

// ---------- Approach 3: Heights + Monotonic Stack ----------
int numSubmatStack(const Grid& mat) {
    int n = mat[0].size(), total = 0;
    vector<int> h(n, 0);
    for (auto& row : mat) {
        for (int c = 0; c < n; c++) h[c] = row[c] ? h[c] + 1 : 0;
        vector<int> cnt(n, 0);
        vector<int> st;                                            // indices with increasing heights
        for (int c = 0; c < n; c++) {
            while (!st.empty() && h[st.back()] >= h[c]) st.pop_back();
            int p = st.empty() ? -1 : st.back();                   // previous strictly smaller
            cnt[c] = (p >= 0 ? cnt[p] : 0) + h[c] * (c - p);
            total += cnt[c];
            st.push_back(c);
        }
    }
    return total;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 0, 1}, {1, 1, 0}, {1, 1, 0}},
                          {{0, 1, 1, 0}, {0, 1, 1, 1}, {1, 1, 1, 0}},
                          {{1, 1}, {1, 1}},
                          {{0}},
                          {{1, 1, 1}}};
    for (auto& g : tests) {
        cout << "brute : " << numSubmatBrute(g) << "\n";
        cout << "walk  : " << numSubmat(g) << "\n";
        cout << "stack : " << numSubmatStack(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Loop condition `k >= 0 && h[k] > 0` stops the walk early at a zero column.
 * - A vector<int> used with back()/pop_back() serves as a stack.
 * - 2-D prefix sum: P[r+1][c+1] = g[r][c] + P[r][c+1] + P[r+1][c] - P[r][c].
 */
