/*
 * 0279. Perfect Squares  |  Medium  |  1-D DP
 * Link: https://leetcode.com/problems/perfect-squares/
 *
 * Problem: Fewest perfect squares (1, 4, 9, ...) that sum to n.
 *
 * Examples:
 *   n = 12  -> 3   (4 + 4 + 4)
 *   n = 13  -> 2   (4 + 9)
 *   n = 1   -> 1
 *   n = 7   -> 4   (4 + 1 + 1 + 1)
 *   n = 100 -> 1
 *
 * Approaches:
 *   1. BFS over remainders     O(n sqrt n) time, O(n) space
 *   2. Bottom-up DP  ⭐        O(n sqrt n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: BFS over Remainders ----------
int numSquaresBFS(int n) {
    vector<bool> seen(n + 1, false);
    queue<int> q;
    q.push(n);
    seen[n] = true;
    for (int level = 1; !q.empty(); level++) {
        for (int sz = q.size(); sz > 0; sz--) {
            int cur = q.front();
            q.pop();
            for (int j = 1; j * j <= cur; j++) {
                int rest = cur - j * j;
                if (rest == 0) return level;          // first level to hit 0 is the fewest squares
                if (!seen[rest]) { seen[rest] = true; q.push(rest); }
            }
        }
    }
    return -1;
}

// ---------- Approach 2: Bottom-up DP ⭐ ----------
int numSquares(int n) {
    vector<int> dp(n + 1, INT_MAX);
    dp[0] = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j * j <= i; j++)
            dp[i] = min(dp[i], dp[i - j * j] + 1);    // last square used is j*j
    return dp[n];
}

// ---------- Driver ----------
int main() {
    for (int n : {12, 13, 1, 7, 100}) {
        cout << "bfs: " << numSquaresBFS(n) << "\n";
        cout << "dp : " << numSquares(n) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - for (int j = 1; j * j <= i; j++) avoids floating-point sqrt.
 * - for (int sz = q.size(); sz > 0; sz--) processes exactly one BFS level.
 * - for (int n : {12, 13, ...}) iterates an initializer list directly.
 */
