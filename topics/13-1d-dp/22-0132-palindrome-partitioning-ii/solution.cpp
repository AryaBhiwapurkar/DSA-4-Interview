/*
 * 0132. Palindrome Partitioning II  |  Hard  |  1-D Dynamic Programming
 * Link: https://leetcode.com/problems/palindrome-partitioning-ii/
 *
 * Problem: Minimum cuts so that every piece of s is a palindrome.
 *
 * Examples:
 *   "aab"      -> 1
 *   "a"        -> 0
 *   "ab"       -> 1
 *   "abccbc"   -> 2
 *   "racecar"  -> 0
 *
 * Approaches:
 *   1. Palindrome table + cuts DP  ⭐   O(n^2) time, O(n^2) space   <- go-to
 *   2. Expand around centres           O(n^2) time, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Palindrome Table + Cuts DP ⭐ ----------
int minCut(const string& s) {
    int n = s.size();
    vector<vector<bool>> pal(n, vector<bool>(n, false));
    vector<int> cuts(n);
    for (int i = 0; i < n; i++) {
        cuts[i] = i;                                   // worst case: every char alone
        for (int j = 0; j <= i; j++) {
            if (s[j] == s[i] && (i - j < 2 || pal[j + 1][i - 1])) {
                pal[j][i] = true;
                cuts[i] = j == 0 ? 0 : min(cuts[i], cuts[j - 1] + 1);   // s[j..i] is the last piece
            }
        }
    }
    return cuts[n - 1];
}

// ---------- Approach 2: Expand Around Centres ----------
int minCutCentres(const string& s) {
    int n = s.size();
    vector<int> cuts(n);
    for (int i = 0; i < n; i++) cuts[i] = i;
    for (int c = 0; c < n; c++)
        for (int odd = 0; odd < 2; odd++)              // odd = 0: centre c, odd = 1: between c and c+1
            for (int l = c, r = c + odd; l >= 0 && r < n && s[l] == s[r]; l--, r++)
                cuts[r] = min(cuts[r], l == 0 ? 0 : cuts[l - 1] + 1);   // cuts[l-1] is final (l-1 < r)
    return cuts[n - 1];
}

// ---------- Driver ----------
int main() {
    for (string s : {"aab", "a", "ab", "abccbc", "racecar"}) {
        cout << "table  : " << minCut(s) << "\n";
        cout << "centres: " << minCutCentres(s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<vector<bool>> is bit-packed: 2000 x 2000 costs ~0.5 MB.
 * - Two loop variables in one for: for (int l = c, r = c + odd; ...; l--, r++).
 * - for (string s : {"aab", ...}) iterates an initializer_list of C strings converted to string.
 */
