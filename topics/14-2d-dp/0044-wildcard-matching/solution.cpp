/*
 * 0044. Wildcard Matching  |  Hard  |  2-D DP
 * Link: https://leetcode.com/problems/wildcard-matching/
 *
 * Problem: Does pattern p ('?' = any one char, '*' = any sequence) match all of s?
 *
 * Examples:
 *   "aa", "a"            -> false
 *   "aa", "*"            -> true
 *   "cb", "?a"           -> false
 *   "adceb", "*a*b"      -> true
 *   "acdcb", "a*c?b"     -> false
 *   "", "***"            -> true
 *   "abc", ""            -> false
 *
 * Approaches:
 *   1. Memoised recursion on (i, j)        O(mn) time, O(mn) space
 *   2. Bottom-up DP, two rows  ⭐          O(mn) time, O(n) space   <- go-to
 *   3. Greedy with star backtracking       O(mn) worst, O(1) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Memoised Recursion ----------
bool isMatchMemo(const string& s, const string& p) {
    int m = s.size(), n = p.size();
    vector<vector<int>> memo(m + 1, vector<int>(n + 1, -1));
    function<bool(int, int)> f = [&](int i, int j) -> bool {   // s[i:] vs p[j:]
        if (j == n) return i == m;
        if (memo[i][j] != -1) return memo[i][j];
        bool res;
        if (p[j] == '*') res = f(i, j + 1) || (i < m && f(i + 1, j));   // empty, or eat one and stay
        else res = i < m && (p[j] == '?' || p[j] == s[i]) && f(i + 1, j + 1);
        memo[i][j] = res;
        return res;
    };
    return f(0, 0);
}

// ---------- Approach 2: Bottom-up DP, Two Rows ⭐ ----------
bool isMatch(const string& s, const string& p) {
    int m = s.size(), n = p.size();
    vector<bool> prev(n + 1, false), cur(n + 1);
    prev[0] = true;
    for (int j = 1; j <= n; j++) prev[j] = prev[j - 1] && p[j - 1] == '*';   // "" vs all-star prefix
    for (int i = 1; i <= m; i++) {
        cur[0] = false;                                // non-empty s vs empty pattern
        for (int j = 1; j <= n; j++) {
            if (p[j - 1] == '*') cur[j] = cur[j - 1] || prev[j];        // star empty | star eats s[i-1]
            else cur[j] = (p[j - 1] == '?' || p[j - 1] == s[i - 1]) && prev[j - 1];
        }
        swap(prev, cur);
    }
    return prev[n];
}

// ---------- Approach 3: Greedy with Star Backtracking ----------
bool isMatchGreedy(const string& s, const string& p) {
    int i = 0, j = 0, star = -1, mark = 0;             // star = last '*' in p, mark = s index it starts at
    while (i < (int)s.size()) {
        if (j < (int)p.size() && (p[j] == '?' || p[j] == s[i])) { i++; j++; }
        else if (j < (int)p.size() && p[j] == '*') { star = j++; mark = i; }   // try star = "" first
        else if (star != -1) { j = star + 1; i = ++mark; }                    // star eats one more
        else return false;
    }
    while (j < (int)p.size() && p[j] == '*') j++;      // trailing stars match ""
    return j == (int)p.size();
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"aa", "a"}, {"aa", "*"}, {"cb", "?a"}, {"adceb", "*a*b"},
                                          {"acdcb", "a*c?b"}, {"", "***"}, {"abc", ""}};
    cout << boolalpha;
    for (auto& [s, p] : tests) {
        cout << "memo  : " << isMatchMemo(s, p) << "\n";
        cout << "dp    : " << isMatch(s, p) << "\n";
        cout << "greedy: " << isMatchGreedy(s, p) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<vector<int>> memo with -1/0/1 stores "unknown/false/true" for a bool DP.
 * - swap(prev, cur) exchanges two vectors in O(1).
 * - star = j++ stores the old j, then advances it.
 */
