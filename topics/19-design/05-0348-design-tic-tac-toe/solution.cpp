/*
 * 0348. Design Tic-Tac-Toe  |  Medium  |  Design  (Premium)
 * Link: https://leetcode.com/problems/design-tic-tac-toe/
 *
 * Problem: n x n board; move(row, col, player) returns 0, or the winner (1/2)
 *          once a row, column or main diagonal is full of that player's marks.
 *          Moves are always valid and stop after a win.
 *
 * Examples:
 *   n=3: (0,0,1) (0,2,2) (2,2,1) (1,1,2) (2,0,1) (1,0,2) (2,1,1)
 *     -> [null,0,0,0,0,0,0,1]
 *   n=2: (0,1,1) (1,1,2) (1,0,1)                          (anti-diagonal win)
 *     -> [null,0,0,1]
 *   n=3: (0,0,2) (0,1,1) (1,1,2) (0,2,1) (2,2,2)          (player 2, main diagonal)
 *     -> [null,0,0,0,0,2]
 *
 * Approaches:
 *   1. Store the board, check lines   O(n) per move, O(n^2) space
 *   2. Line counters  ⭐               O(1) per move, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Store the Board, Check Lines ----------
class TicTacToeBoard {
    int n;
    vector<vector<int>> g;
    bool line(int r0, int c0, int dr, int dc, int p) {   // n cells from (r0,c0) stepping (dr,dc)
        for (int i = 0; i < n; i++)
            if (g[r0 + i * dr][c0 + i * dc] != p) return false;
        return true;
    }
public:
    TicTacToeBoard(int n) : n(n), g(n, vector<int>(n, 0)) {}
    int move(int r, int c, int p) {
        g[r][c] = p;
        bool win = line(r, 0, 0, 1, p) || line(0, c, 1, 0, p) ||
                   (r == c && line(0, 0, 1, 1, p)) || (r + c == n - 1 && line(0, n - 1, 1, -1, p));
        return win ? p : 0;
    }
};

// ---------- Approach 2: Line Counters ⭐ ----------
class TicTacToe {
    int n, diag = 0, anti = 0;
    vector<int> rows, cols;
public:
    TicTacToe(int n) : n(n), rows(n, 0), cols(n, 0) {}
    int move(int r, int c, int player) {
        int d = player == 1 ? 1 : -1;              // sign encodes the owner
        rows[r] += d;
        cols[c] += d;
        if (r == c) diag += d;
        if (r + c == n - 1) anti += d;             // separate if: the centre is on both
        if (abs(rows[r]) == n || abs(cols[c]) == n || abs(diag) == n || abs(anti) == n) return player;
        return 0;
    }
};

// ---------- Driver ----------
template <class T>
void run(const string& label, int n, const vector<array<int, 3>>& moves) {
    T t(n);
    cout << label << ": [null";                    // first op is the constructor
    for (auto& [r, c, p] : moves) cout << "," << t.move(r, c, p);
    cout << "]\n";
}

int main() {
    vector<pair<int, vector<array<int, 3>>>> tests = {
        {3, {{0, 0, 1}, {0, 2, 2}, {2, 2, 1}, {1, 1, 2}, {2, 0, 1}, {1, 0, 2}, {2, 1, 1}}},
        {2, {{0, 1, 1}, {1, 1, 2}, {1, 0, 1}}},
        {3, {{0, 0, 2}, {0, 1, 1}, {1, 1, 2}, {0, 2, 1}, {2, 2, 2}}},
    };
    for (auto& [n, moves] : tests) {
        run<TicTacToeBoard>("board   ", n, moves);
        run<TicTacToe>("counters", n, moves);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Member init list order follows declaration order: n is declared before rows/cols, so rows(n) is safe.
 * - for (auto& [r, c, p] : moves) unpacks a std::array<int,3> with structured bindings.
 * - One line-check helper with a (dr, dc) step covers rows, columns and both diagonals.
 */
