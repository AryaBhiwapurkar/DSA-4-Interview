/*
 * 0059. Spiral Matrix II  |  Medium  |  Math & Geometry
 * Link: https://leetcode.com/problems/spiral-matrix-ii/
 *
 * Problem: Build an n x n matrix holding 1..n^2 in clockwise spiral order.
 *
 * Examples:
 *   n = 3   -> [[1,2,3],[8,9,4],[7,6,5]]
 *   n = 1   -> [[1]]
 *   n = 4   -> [[1,2,3,4],[12,13,14,5],[11,16,15,6],[10,9,8,7]]
 *   n = 2   -> [[1,2],[4,3]]
 *
 * Approaches:
 *   1. Direction vector, turn when blocked   O(n^2) time, O(1) extra
 *   2. Four shrinking bounds  ⭐             O(n^2) time, O(1) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Direction Vector, Turn When Blocked ----------
Grid generateMatrixTurn(int n) {
    Grid m(n, vector<int>(n, 0));
    int dr[] = {0, 1, 0, -1}, dc[] = {1, 0, -1, 0};   // right, down, left, up
    int r = 0, c = 0, d = 0;
    for (int v = 1; v <= n * n; v++) {
        m[r][c] = v;
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nc < 0 || nr >= n || nc >= n || m[nr][nc] != 0) {   // blocked: turn clockwise
            d = (d + 1) % 4;
            nr = r + dr[d], nc = c + dc[d];
        }
        r = nr, c = nc;
    }
    return m;
}

// ---------- Approach 2: Four Shrinking Bounds ⭐ ----------
Grid generateMatrix(int n) {
    Grid m(n, vector<int>(n));
    int top = 0, bottom = n - 1, left = 0, right = n - 1, v = 1;
    while (v <= n * n) {
        for (int c = left; c <= right; c++) m[top][c] = v++;
        top++;
        for (int r = top; r <= bottom; r++) m[r][right] = v++;
        right--;
        for (int c = right; c >= left; c--) m[bottom][c] = v++;   // square: no extra guard needed
        bottom--;
        for (int r = bottom; r >= top; r--) m[r][left] = v++;
        left++;
    }
    return m;
}

// ---------- Driver ----------
string str(const Grid& g) {
    string s = "[";
    for (size_t i = 0; i < g.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < g[i].size(); j++) s += (j ? "," : "") + to_string(g[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    for (int n : {3, 1, 4, 2}) {
        cout << "turn  : " << str(generateMatrixTurn(n)) << "\n";
        cout << "bounds: " << str(generateMatrix(n)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<vector<int>> m(n, vector<int>(n, 0)) builds an n x n zero grid.
 * - m[top][c] = v++ writes then increments the counter.
 * - for (int n : {3, 1, 4, 2}) loops over an initializer list.
 */
