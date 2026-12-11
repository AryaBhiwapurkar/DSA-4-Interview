/*
 * 1351. Count Negative Numbers in a Sorted Matrix  |  Easy  |  Binary Search
 * Link: https://leetcode.com/problems/count-negative-numbers-in-a-sorted-matrix/
 *
 * Problem: Rows and columns are non-increasing. Count the negative cells.
 *
 * Examples:
 *   [[4,3,2,-1],[3,2,1,-1],[1,1,-1,-2],[-1,-1,-2,-3]]   -> 8
 *   [[3,2],[1,0]]                                       -> 0
 *   [[-1]]                                              -> 1
 *   [[5,1,0],[-5,-5,-5]]                                -> 3
 *   [[3,-1],[-1,-2]]                                    -> 3
 *
 * Approaches:
 *   1. Brute force                O(m*n) time, O(1) space
 *   2. Binary search per row      O(m log n) time, O(1) space
 *   3. Staircase walk  ⭐         O(m + n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Brute Force ----------
int countNegativesBrute(const Grid& g) {
    int cnt = 0;
    for (auto& row : g)
        for (int v : row) cnt += v < 0;
    return cnt;
}

// ---------- Approach 2: Binary Search per Row ----------
int countNegativesBinary(const Grid& g) {
    int cnt = 0, n = g[0].size();
    for (auto& row : g) {
        int lo = 0, hi = n;                    // first index with row[i] < 0, or n
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (row[mid] < 0) hi = mid;
            else lo = mid + 1;
        }
        cnt += n - lo;
    }
    return cnt;
}

// ---------- Approach 3: Staircase Walk ⭐ ----------
int countNegatives(const Grid& grid) {
    int n = grid[0].size(), c = n, cnt = 0;   // c = first negative column so far
    for (auto& row : grid) {
        while (c > 0 && row[c - 1] < 0) c--;   // boundary only moves left going down
        cnt += n - c;
    }
    return cnt;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{4, 3, 2, -1}, {3, 2, 1, -1}, {1, 1, -1, -2}, {-1, -1, -2, -3}},
                          {{3, 2}, {1, 0}}, {{-1}}, {{5, 1, 0}, {-5, -5, -5}}, {{3, -1}, {-1, -2}}};
    for (auto& g : tests) {
        cout << "brute    : " << countNegativesBrute(g) << "\n";
        cout << "binary   : " << countNegativesBinary(g) << "\n";
        cout << "staircase: " << countNegatives(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - cnt += v < 0; adds a bool (0 or 1) directly.
 * - hi = n (not n - 1) lets the search return n when a row has no negatives.
 * - The pointer c lives outside the row loop; that is what makes it O(m + n).
 */
