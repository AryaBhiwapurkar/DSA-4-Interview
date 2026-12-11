/*
 * 0037. Sudoku Solver  |  Hard  |  Backtracking
 * Link: https://leetcode.com/problems/sudoku-solver/
 *
 * Problem: Fill a 9x9 sudoku in place (unique solution guaranteed).
 *
 * Examples:
 *   53..7.... 6..195... .98....6. 8...6...3 4..8.3..1 7...2...6 .6....28. ...419..5 ....8..79
 *     -> 534678912 672195348 198342567 859761423 426853791 713924856 961537284 287419635 345286179
 *   the same solution with the main diagonal blanked   -> the same solution
 *   an already solved board                            -> unchanged
 *
 * Approaches:
 *   1. Backtracking, scan to validate   O(9^E * 27) time, O(E) space
 *   2. Backtracking with bitmasks  ⭐   O(9^E) worst time, O(E) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Board = vector<vector<char>>;

// ---------- Approach 1: Backtracking, Scan to Validate ----------
bool ok(const Board& b, int r, int c, char d) {
    for (int i = 0; i < 9; i++) {
        if (b[r][i] == d || b[i][c] == d) return false;
        if (b[r / 3 * 3 + i / 3][c / 3 * 3 + i % 3] == d) return false;   // i-th cell of the box
    }
    return true;
}

bool solveScan(Board& b) {
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            if (b[r][c] != '.') continue;
            for (char d = '1'; d <= '9'; d++) {
                if (!ok(b, r, c, d)) continue;
                b[r][c] = d;
                if (solveScan(b)) return true;
                b[r][c] = '.';
            }
            return false;                      // no digit fits this cell
        }
    return true;                               // no empty cell left
}

void solveSudokuScan(Board& board) { solveScan(board); }

// ---------- Approach 2: Backtracking with Bitmasks ⭐ ----------
struct Solver {
    int rows[9] = {}, cols[9] = {}, boxes[9] = {};   // bit d set = digit d used
    vector<pair<int, int>> empties;
    Board& b;
    explicit Solver(Board& board) : b(board) {
        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++) {
                if (b[r][c] == '.') { empties.push_back({r, c}); continue; }
                flip(r, c, b[r][c] - '0');
            }
    }
    void flip(int r, int c, int d) {           // toggles digit d in all three masks
        rows[r] ^= 1 << d;
        cols[c] ^= 1 << d;
        boxes[(r / 3) * 3 + c / 3] ^= 1 << d;
    }
    bool dfs(size_t i) {
        if (i == empties.size()) return true;
        auto [r, c] = empties[i];
        int used = rows[r] | cols[c] | boxes[(r / 3) * 3 + c / 3];
        for (int d = 1; d <= 9; d++) {
            if (used >> d & 1) continue;
            flip(r, c, d);
            b[r][c] = '0' + d;
            if (dfs(i + 1)) return true;       // stop at the first (unique) solution
            flip(r, c, d);                     // undo
            b[r][c] = '.';
        }
        return false;
    }
};

void solveSudoku(Board& board) {
    Solver s(board);
    s.dfs(0);
}

// ---------- Driver ----------
Board parse(const vector<string>& rows) {
    Board b;
    for (auto& s : rows) b.push_back(vector<char>(s.begin(), s.end()));
    return b;
}

string str(const Board& b) {
    string s;
    for (auto& row : b) s += string(row.begin(), row.end()) + " ";
    return s;
}

int main() {
    vector<string> puzzle = {"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
                             "7...2...6", ".6....28.", "...419..5", "....8..79"};
    vector<string> solved = {"534678912", "672195348", "198342567", "859761423", "426853791",
                             "713924856", "961537284", "287419635", "345286179"};
    vector<string> diag = solved;
    for (int i = 0; i < 9; i++) diag[i][i] = '.';
    for (auto& t : {puzzle, diag, solved}) {
        Board a = parse(t), b = parse(t);
        solveSudokuScan(a);
        solveSudoku(b);
        cout << "scan: " << str(a) << "\n";
        cout << "mask: " << str(b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - XOR toggling (mask ^= 1 << d) both sets and clears a bit: one helper for place and undo.
 * - Box of (r, c): (r / 3) * 3 + c / 3; the i-th cell of that box: (r/3*3 + i/3, c/3*3 + i%3).
 * - Board& b as a struct member lets the solver mutate the caller's board.
 * - '0' + d converts a digit to its char.
 */
