/*
 * 0885. Spiral Matrix III  |  Medium  |  Math & Geometry
 * Link: https://leetcode.com/problems/spiral-matrix-iii/
 *
 * Problem: From (rStart, cStart) facing east, walk a clockwise outward spiral
 *          (it may leave the grid). Return grid cells in first-visit order.
 *
 * Examples:
 *   1, 4, 0, 0   -> [[0,0],[0,1],[0,2],[0,3]]
 *   5, 6, 1, 4   -> [[1,4],[1,5],[2,5],[2,4],[2,3],[1,3],[0,3],[0,4],[0,5],[3,5],[3,4],[3,3],[3,2],[2,2],
 *                    [1,2],[0,2],[4,5],[4,4],[4,3],[4,2],[4,1],[3,1],[2,1],[1,1],[0,1],[4,0],[3,0],[2,0],[1,0],[0,0]]
 *   1, 1, 0, 0   -> [[0,0]]
 *   2, 2, 0, 0   -> [[0,0],[0,1],[1,1],[1,0]]
 *   3, 1, 2, 0   -> [[2,0],[1,0],[0,0]]
 *
 * Approaches:
 *   1. Sort cells by spiral position   O(RC log RC) time, O(RC) space
 *   2. Walk the spiral  ⭐              O(max(R,C)^2) time, O(1) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Cells = vector<vector<int>>;

// ---------- Approach 1: Sort Cells by Spiral Position ----------
// Ring d >= 1 starts at (-(d-1), d) and runs: right side down, bottom leftwards, left side up, top rightwards.
long long spiralKey(int r, int c) {
    int d = max(abs(r), abs(c));
    if (d == 0) return 0;
    long long base = 1 + 4LL * d * (d - 1);    // cells in rings 0..d-1 = (2d-1)^2
    int off;
    if (c == d && r > -d) off = r + d - 1;              // right side
    else if (r == d) off = 2 * d - 1 + (d - c);         // bottom
    else if (c == -d) off = 4 * d - 1 + (d - r);        // left side
    else off = 6 * d - 1 + (c + d);                     // top
    return base + off;
}

Cells spiralMatrixIIISort(int rows, int cols, int rStart, int cStart) {
    Cells res;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) res.push_back({r, c});
    sort(res.begin(), res.end(), [&](const vector<int>& a, const vector<int>& b) {
        return spiralKey(a[0] - rStart, a[1] - cStart) < spiralKey(b[0] - rStart, b[1] - cStart);
    });
    return res;
}

// ---------- Approach 2: Walk the Spiral ⭐ ----------
Cells spiralMatrixIII(int rows, int cols, int rStart, int cStart) {
    const int DR[] = {0, 1, 0, -1}, DC[] = {1, 0, -1, 0};   // E, S, W, N
    Cells res = {{rStart, cStart}};
    int r = rStart, c = cStart, dir = 0;
    for (int len = 1; (int)res.size() < rows * cols; len++)
        for (int run = 0; run < 2; run++) {     // two runs per length: 1,1,2,2,3,3,...
            for (int s = 0; s < len; s++) {
                r += DR[dir], c += DC[dir];
                if (r >= 0 && r < rows && c >= 0 && c < cols) res.push_back({r, c});   // keep in-grid cells only
            }
            dir = (dir + 1) % 4;
        }
    return res;
}

// ---------- Driver ----------
string str(const Cells& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ",[" : "[") + to_string(v[i][0]) + "," + to_string(v[i][1]) + "]";
    return s + "]";
}

int main() {
    vector<array<int, 4>> tests = {{1, 4, 0, 0}, {5, 6, 1, 4}, {1, 1, 0, 0}, {2, 2, 0, 0}, {3, 1, 2, 0}};
    for (auto [R, C, r0, c0] : tests) {
        cout << "sort: " << str(spiralMatrixIIISort(R, C, r0, c0)) << "\n";
        cout << "walk: " << str(spiralMatrixIII(R, C, r0, c0)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Direction arrays DR/DC with dir = (dir + 1) % 4 turn right without if-chains.
 * - for (int len = 1; cond; len++) lets the loop condition check the result size each length.
 * - A lambda comparator capturing rStart/cStart sorts cells by a computed key.
 */
