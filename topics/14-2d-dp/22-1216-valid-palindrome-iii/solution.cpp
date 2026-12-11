/*
 * 1216. Valid Palindrome III  |  Hard  |  2-D Dynamic Programming  (Premium)
 * Link: https://leetcode.com/problems/valid-palindrome-iii/
 *
 * Problem: Can s become a palindrome by removing at most k characters?
 *
 * Examples:
 *   "abcdeca", 2    -> true
 *   "abbababa", 1   -> true
 *   "abc", 1        -> false
 *   "a", 1          -> true
 *   "abca", 1       -> true
 *
 * Approaches:
 *   1. Two pointers with a deletion budget   O(2^k * n) time, O(k) space
 *   2. Interval DP (min deletions <= k)  ⭐   O(n^2) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Two Pointers with a Deletion Budget ----------
bool canFix(const string& s, int i, int j, int k) {
    while (i < j && s[i] == s[j]) { i++; j--; }
    if (i >= j) return true;
    if (k == 0) return false;
    return canFix(s, i + 1, j, k - 1) || canFix(s, i, j - 1, k - 1);   // delete left or right
}

bool isValidPalindromeBudget(const string& s, int k) {
    return canFix(s, 0, (int)s.size() - 1, k);
}

// ---------- Approach 2: Interval DP ⭐ ----------
bool isValidPalindrome(const string& s, int k) {
    int n = s.size();
    vector<int> dp(n, 0);                      // dp[j] = deletions for s[i..j], current row i
    for (int i = n - 2; i >= 0; i--) {
        int diag = 0;                          // old dp[j-1] from row i + 1 (= dp[i+1][j-1])
        for (int j = i + 1; j < n; j++) {
            int below = dp[j];                 // dp[i+1][j]
            dp[j] = s[i] == s[j] ? diag : 1 + min(below, dp[j - 1]);   // dp[j-1] is dp[i][j-1]
            diag = below;
        }
    }
    return dp[n - 1] <= k;
}

// ---------- Driver ----------
int main() {
    vector<pair<string, int>> tests = {{"abcdeca", 2}, {"abbababa", 1}, {"abc", 1}, {"a", 1}, {"abca", 1}};
    cout << boolalpha;
    for (auto& [s, k] : tests) {
        cout << "budget  : " << isValidPalindromeBudget(s, k) << "\n";
        cout << "interval: " << isValidPalindrome(s, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - A 1-D rolling row needs the old left value (diagonal) saved before it is overwritten.
 * - Short-circuit `||` stops at the first successful branch.
 * - (int)s.size() - 1 avoids unsigned wrap-around when s is empty.
 */
