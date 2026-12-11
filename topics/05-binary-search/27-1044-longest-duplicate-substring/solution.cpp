/*
 * 1044. Longest Duplicate Substring  |  Hard  |  Binary Search
 * Link: https://leetcode.com/problems/longest-duplicate-substring/
 *
 * Problem: Return a longest substring occurring at least twice (overlaps
 *          allowed), or "" if none. This code returns the first one found.
 *
 * Examples:
 *   "banana"      -> "ana"
 *   "abcd"        -> ""
 *   "aa"          -> "a"
 *   "aaaaa"       -> "aaaa"
 *   "abcabcbb"    -> "abc"
 *
 * Approaches:
 *   1. Brute force by length               O(n^3) worst time, O(n^2) space
 *   2. Binary search + Rabin-Karp  ⭐      O(n log n) expected, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

// ---------- Approach 1: Brute Force by Length ----------
string longestDupSubstringBrute(const string& s) {
    int n = s.size();
    for (int L = n - 1; L >= 1; L--) {
        unordered_set<string> seen;
        for (int i = 0; i + L <= n; i++)
            if (!seen.insert(s.substr(i, L)).second) return s.substr(i, L);
    }
    return "";
}

// ---------- Approach 2: Binary Search + Rabin-Karp ⭐ ----------
// Start index of a window of length L that appeared earlier, or -1.
int findRepeat(const string& s, int L) {
    const ull B = 131;                         // ull wraps mod 2^64; hits are verified below
    ull h = 0, pw = 1;
    for (int i = 0; i < L; i++) { h = h * B + s[i]; pw *= B; }
    unordered_map<ull, vector<int>> seen{{h, {0}}};
    for (int i = 1; i + L <= (int)s.size(); i++) {
        h = h * B - s[i - 1] * pw + s[i + L - 1];   // drop left char, add right char
        auto& starts = seen[h];
        for (int j : starts)
            if (s.compare(j, L, s, i, L) == 0) return i;   // real match, not a collision
        starts.push_back(i);
    }
    return -1;
}

string longestDupSubstring(const string& s) {
    int lo = 0, hi = s.size() - 1, start = 0;  // lo is always 0 or a length that was found
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;      // upper midpoint: largest feasible length
        int at = findRepeat(s, mid);
        if (at != -1) { lo = mid; start = at; }
        else hi = mid - 1;
    }
    return s.substr(start, lo);
}

// ---------- Driver ----------
int main() {
    for (string s : {"banana", "abcd", "aa", "aaaaa", "abcabcbb"}) {
        cout << "brute: \"" << longestDupSubstringBrute(s) << "\"\n";
        cout << "hash : \"" << longestDupSubstring(s) << "\"\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - unsigned long long arithmetic wraps mod 2^64 by definition, so the rolling hash can't overflow-UB.
 * - seen.insert(x).second is false when x was already present.
 * - s.compare(j, L, s, i, L) compares two substrings without allocating copies.
 */
