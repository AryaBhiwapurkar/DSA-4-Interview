/*
 * 0161. One Edit Distance  |  Medium  |  Two Pointers  (Premium)
 * Link: https://leetcode.com/problems/one-edit-distance/
 *
 * Problem: Are s and t exactly one insert / delete / replace apart?
 *
 * Examples:
 *   "ab",  "acb"  -> true
 *   "",    ""     -> false
 *   "a",   ""     -> true
 *   "abc", "abd"  -> true
 *   "abc", "abc"  -> false
 *   "ab",  "ba"   -> false
 *   "a",   "abc"  -> false
 *
 * Approaches:
 *   1. Edit distance DP == 1   O(mn) time, O(mn) space
 *   2. Single scan  ⭐         O(n) time, O(1) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Edit Distance DP ----------
bool isOneEditDistanceDP(const string& s, const string& t) {
    int m = s.size(), n = t.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));
    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = s[i - 1] == t[j - 1] ? dp[i - 1][j - 1]
                                            : 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
    return dp[m][n] == 1;
}

// ---------- Approach 2: Single Scan ⭐ ----------
bool isOneEditDistance(string s, string t) {
    if (s.size() > t.size()) swap(s, t);       // s is the shorter one
    int m = s.size(), n = t.size();
    if (n - m > 1) return false;
    for (int i = 0; i < m; i++)
        if (s[i] != t[i]) {
            if (m == n) return s.compare(i + 1, string::npos, t, i + 1) == 0;   // replace
            return s.compare(i, string::npos, t, i + 1) == 0;                   // insert into s
        }
    return n == m + 1;                         // no mismatch: only an extra last char works
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"ab", "acb"}, {"", ""}, {"a", ""}, {"abc", "abd"},
                                          {"abc", "abc"}, {"ab", "ba"}, {"a", "abc"}};
    cout << boolalpha;
    for (auto& [s, t] : tests) {
        cout << "dp  : " << isOneEditDistanceDP(s, t) << "\n";
        cout << "scan: " << isOneEditDistance(s, t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - s.compare(pos, npos, t, tpos) == 0 compares two suffixes without building substrings.
 * - Taking strings by value lets the function swap them freely.
 * - min({a, b, c}) takes an initializer list for a three-way min.
 */
