/*
 * 0867. Transpose Matrix  |  Easy  |  Math & Geometry
 * Link: https://leetcode.com/problems/transpose-matrix/
 *
 * Problem: Return the transpose (rows <-> columns) of an m x n matrix.
 *
 * Examples:
 *   [[1,2,3],[4,5,6],[7,8,9]]   -> [[1,4,7],[2,5,8],[3,6,9]]
 *   [[1,2,3],[4,5,6]]           -> [[1,4],[2,5],[3,6]]
 *   [[5]]                       -> [[5]]
 *   [[1,2,3]]                   -> [[1],[2],[3]]
 *
 * Approaches:
 *   1. Swap in place when square (else build new)   O(mn) time, O(1) extra if square
 *   2. Build a new n x m matrix  ⭐                  O(mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

Grid transpose(const Grid& matrix);            // defined below (approach 1 falls back to it)

// ---------- Approach 1: Swap In Place When Square ----------
Grid transposeInPlace(Grid matrix) {
    int m = matrix.size(), n = matrix[0].size();
    if (m != n) return transpose(matrix);      // shape changes: in place is impossible
    for (int r = 0; r < n; r++)
        for (int c = r + 1; c < n; c++) swap(matrix[r][c], matrix[c][r]);   // upper triangle only
    return matrix;
}

// ---------- Approach 2: Build a New n x m Matrix ⭐ ----------
Grid transpose(const Grid& matrix) {
    int m = matrix.size(), n = matrix[0].size();
    Grid t(n, vector<int>(m));                 // shape flips: n rows, m columns
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) t[c][r] = matrix[r][c];
    return t;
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
    vector<Grid> tests = {{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, {{1, 2, 3}, {4, 5, 6}}, {{5}}, {{1, 2, 3}}};
    for (auto& g : tests) {
        cout << "inPlace: " << str(transposeInPlace(g)) << "\n";
        cout << "newGrid: " << str(transpose(g)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Grid t(n, vector<int>(m)) allocates the flipped shape up front.
 * - swap(a[r][c], a[c][r]) with c > r touches each pair exactly once.
 * - Taking Grid by value (Grid matrix) gives a copy that may be modified.
 */
