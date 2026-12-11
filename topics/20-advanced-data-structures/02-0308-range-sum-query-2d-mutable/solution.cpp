/*
 * 0308. Range Sum Query 2D - Mutable  |  Hard  |  Advanced Data Structures  (Premium)
 * Link: https://leetcode.com/problems/range-sum-query-2d-mutable/
 *
 * Problem: Support update(r, c, val) (set a cell) and sumRegion(r1, c1, r2, c2)
 *          (inclusive rectangle sum), interleaved.
 *
 * Examples (operation replay):
 *   [[3,0,1,4,2],[5,6,3,2,1],[1,2,0,1,5],[4,1,0,1,7],[1,0,3,0,5]]
 *     sumRegion(2,1,4,3), update(3,2,2), sumRegion(2,1,4,3)        -> [null,8,null,10]
 *   [[1,2],[3,4]]
 *     sumRegion(0,0,1,1), update(1,0,0), sumRegion(1,0,1,1), sumRegion(0,1,1,1)
 *                                                                   -> [null,10,null,4,6]
 *   [[1]]  sumRegion(0,0,0,0), update(0,0,-5), sumRegion(0,0,0,0)   -> [null,1,null,-5]
 *
 * Approaches:
 *   1. Plain matrix                O(1) update, O(mn) query
 *   2. Row prefix sums             O(n) update, O(m) query
 *   3. 2-D Fenwick tree  ⭐        O(log m * log n) both   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Plain Matrix ----------
class NumMatrixPlain {
    Grid a;
public:
    explicit NumMatrixPlain(const Grid& m) : a(m) {}
    void update(int r, int c, int v) { a[r][c] = v; }
    int sumRegion(int r1, int c1, int r2, int c2) {
        int s = 0;
        for (int r = r1; r <= r2; r++)
            for (int c = c1; c <= c2; c++) s += a[r][c];
        return s;
    }
};

// ---------- Approach 2: Row Prefix Sums ----------
class NumMatrixRows {
    Grid a, pre;                               // pre[r][c+1] = a[r][0] + ... + a[r][c]
public:
    explicit NumMatrixRows(const Grid& m) : a(m), pre(m.size(), vector<int>(m[0].size() + 1, 0)) {
        for (size_t r = 0; r < m.size(); r++)
            for (size_t c = 0; c < m[0].size(); c++) pre[r][c + 1] = pre[r][c] + m[r][c];
    }
    void update(int r, int c, int v) {
        int d = v - a[r][c];
        a[r][c] = v;
        for (size_t k = c + 1; k < pre[r].size(); k++) pre[r][k] += d;   // rest of one row
    }
    int sumRegion(int r1, int c1, int r2, int c2) {
        int s = 0;
        for (int r = r1; r <= r2; r++) s += pre[r][c2 + 1] - pre[r][c1];
        return s;
    }
};

// ---------- Approach 3: 2-D Fenwick Tree ⭐ ----------
class NumMatrix {
    int m, n;
    Grid a, bit;                               // bit is 1-indexed
    void add(int r, int c, int d) {
        for (int i = r + 1; i <= m; i += i & -i)
            for (int j = c + 1; j <= n; j += j & -j) bit[i][j] += d;
    }
    int prefix(int r, int c) {                 // sum of (0,0)..(r,c); 0 if r or c is -1
        int s = 0;
        for (int i = r + 1; i > 0; i -= i & -i)
            for (int j = c + 1; j > 0; j -= j & -j) s += bit[i][j];
        return s;
    }
public:
    explicit NumMatrix(const Grid& matrix)
        : m(matrix.size()), n(matrix[0].size()), a(m, vector<int>(n, 0)), bit(m + 1, vector<int>(n + 1, 0)) {
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) update(r, c, matrix[r][c]);
    }
    void update(int row, int col, int val) {
        add(row, col, val - a[row][col]);      // update sets, so push the delta
        a[row][col] = val;
    }
    int sumRegion(int r1, int c1, int r2, int c2) {
        return prefix(r2, c2) - prefix(r1 - 1, c2) - prefix(r2, c1 - 1) + prefix(r1 - 1, c1 - 1);
    }
};

// ---------- Driver ----------
struct Op { char kind; vector<int> args; };     // 'u' = update, 's' = sumRegion

template <class T> string replay(const Grid& g, const vector<Op>& ops) {
    T obj(g);
    string out = "[null";
    for (auto& op : ops) {
        if (op.kind == 'u') { obj.update(op.args[0], op.args[1], op.args[2]); out += ",null"; }
        else out += "," + to_string(obj.sumRegion(op.args[0], op.args[1], op.args[2], op.args[3]));
    }
    return out + "]";
}

int main() {
    vector<pair<Grid, vector<Op>>> tests = {
        {{{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5}, {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}},
         {{'s', {2, 1, 4, 3}}, {'u', {3, 2, 2}}, {'s', {2, 1, 4, 3}}}},
        {{{1, 2}, {3, 4}}, {{'s', {0, 0, 1, 1}}, {'u', {1, 0, 0}}, {'s', {1, 0, 1, 1}}, {'s', {0, 1, 1, 1}}}},
        {{{1}}, {{'s', {0, 0, 0, 0}}, {'u', {0, 0, -5}}, {'s', {0, 0, 0, 0}}}}};
    for (auto& [g, ops] : tests) {
        cout << "plain  : " << replay<NumMatrixPlain>(g, ops) << "\n";
        cout << "rows   : " << replay<NumMatrixRows>(g, ops) << "\n";
        cout << "fenwick: " << replay<NumMatrix>(g, ops) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - i & -i isolates the lowest set bit; it drives both Fenwick loops.
 * - Nested Fenwick loops give 2-D prefix sums; each dimension costs a log factor.
 * - The member-initialiser list sizes a and bit before the constructor body calls update().
 */
