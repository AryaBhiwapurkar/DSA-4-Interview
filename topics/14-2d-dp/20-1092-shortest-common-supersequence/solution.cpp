/*
 * 1092. Shortest Common Supersequence  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/shortest-common-supersequence/
 *
 * Problem: Shortest string that has both a and b as subsequences (any valid one).
 *
 * Examples (both approaches use the same tie-break, so they print the same string):
 *   "abac", "cab"             -> "cabac"     (length 5)
 *   "aaaaaaaa", "aaaaaaaa"    -> "aaaaaaaa"  (length 8)
 *   "abc", "def"              -> "abcdef"    (length 6, no shared letters)
 *   "ace", "abcde"            -> "abcde"     (length 5, one contains the other)
 *
 * Approaches:
 *   1. DP over suffix strings        O(m*n*(m+n)) time, O(m*n*(m+n)) space
 *   2. LCS table + walk  ⭐          O(m*n) time, O(m*n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: DP Over Suffix Strings ----------
string shortestCommonSupersequenceStrings(const string& a, const string& b) {
    int m = a.size(), n = b.size();
    vector<vector<string>> scs(m + 1, vector<string>(n + 1));
    for (int i = m; i >= 0; i--)
        for (int j = n; j >= 0; j--) {
            if (i == m) scs[i][j] = b.substr(j);
            else if (j == n) scs[i][j] = a.substr(i);
            else if (a[i] == b[j]) scs[i][j] = a[i] + scs[i + 1][j + 1];
            else {
                string x = a[i] + scs[i + 1][j], y = b[j] + scs[i][j + 1];
                scs[i][j] = x.size() <= y.size() ? x : y;   // tie: prefer a's char
            }
        }
    return scs[0][0];
}

// ---------- Approach 2: LCS Table + Walk ⭐ ----------
string shortestCommonSupersequence(const string& a, const string& b) {
    int m = a.size(), n = b.size();
    vector<vector<int>> lcs(m + 1, vector<int>(n + 1, 0));   // LCS of suffixes a[i:], b[j:]
    for (int i = m - 1; i >= 0; i--)
        for (int j = n - 1; j >= 0; j--)
            lcs[i][j] = a[i] == b[j] ? lcs[i + 1][j + 1] + 1 : max(lcs[i + 1][j], lcs[i][j + 1]);
    string res;
    int i = 0, j = 0;
    while (i < m && j < n) {
        if (a[i] == b[j]) { res += a[i]; i++; j++; }              // shared char, written once
        else if (lcs[i + 1][j] >= lcs[i][j + 1]) res += a[i++];   // skipping a[i] keeps the LCS
        else res += b[j++];
    }
    return res + a.substr(i) + b.substr(j);                       // leftovers
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"abac", "cab"}, {"aaaaaaaa", "aaaaaaaa"}, {"abc", "def"}, {"ace", "abcde"}};
    for (auto& [a, b] : tests) {
        string s1 = shortestCommonSupersequenceStrings(a, b), s2 = shortestCommonSupersequence(a, b);
        cout << "strings : " << s1 << " len " << s1.size() << "\n";
        cout << "lcsWalk : " << s2 << " len " << s2.size() << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - char + string (a[i] + scs[...]) works because operator+ has a (char, const string&) overload.
 * - s.substr(i) with i == s.size() returns "" (no exception); i > size throws.
 * - res += a[i++] appends then advances in one expression.
 */
