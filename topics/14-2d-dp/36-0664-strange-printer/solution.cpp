/*
 * 0664. Strange Printer  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/strange-printer/
 *
 * Problem: Each turn prints one character over a contiguous range (overwriting).
 *          Min turns to print s.
 *
 * Examples:
 *   "aaabbb"   -> 2
 *   "aba"      -> 2
 *   "abab"     -> 3
 *   "abcabc"   -> 5
 *   "a"        -> 1
 *
 * Approaches:
 *   1. Plain recursion        exponential time, O(n) space
 *   2. Interval DP  ⭐        O(n^3) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Plain Recursion ----------
int turns(const string& s, int i, int j) {
    if (i > j) return 0;
    int best = 1 + turns(s, i + 1, j);              // s[i] gets its own stroke
    for (int k = i + 1; k <= j; k++)
        if (s[k] == s[i])                           // s[i]'s stroke extends to s[k]
            best = min(best, turns(s, i + 1, k - 1) + turns(s, k, j));
    return best;
}

int strangePrinterRecursive(const string& s) { return turns(s, 0, s.size() - 1); }

// ---------- Approach 2: Interval DP ⭐ ----------
int strangePrinter(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));   // dp[i][j] = 0 when i > j
    auto get = [&](int i, int j) { return i > j ? 0 : dp[i][j]; };
    for (int i = n - 1; i >= 0; i--)                // i downward: dp[i+1][...] is ready
        for (int j = i; j < n; j++) {
            dp[i][j] = 1 + get(i + 1, j);
            for (int k = i + 1; k <= j; k++)
                if (s[k] == s[i]) dp[i][j] = min(dp[i][j], get(i + 1, k - 1) + get(k, j));
        }
    return dp[0][n - 1];
}

// ---------- Driver ----------
int main() {
    vector<string> tests = {"aaabbb", "aba", "abab", "abcabc", "a"};
    for (auto& s : tests) {
        cout << "recursive: " << strangePrinterRecursive(s) << "\n";
        cout << "interval : " << strangePrinter(s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - A small lambda get(i, j) hides the "empty interval = 0" check.
 * - Capturing [&] lets the lambda read dp as it is being filled.
 * - Iterate i from n-1 down and j from i up for "first character" interval DP.
 */
