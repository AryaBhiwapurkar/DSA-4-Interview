/*
 * 0940. Distinct Subsequences II  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/distinct-subsequences-ii/
 *
 * Problem: Number of distinct non-empty subsequences of s, mod 1e9+7.
 *
 * Examples:
 *   "abc"   -> 7
 *   "aba"   -> 6
 *   "aaa"   -> 3
 *   "abab"  -> 11
 *   "z"     -> 1
 *
 * Approaches:
 *   1. Generate all subsequences into a set   O(2^n * n) time, O(2^n * n) space
 *   2. Counts by last character  ⭐           O(26 n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

// ---------- Approach 1: Generate All Subsequences into a Set ----------
int distinctSubseqIIBrute(const string& s) {
    int n = s.size();
    unordered_set<string> seen;
    for (int mask = 1; mask < (1 << n); mask++) {   // every non-empty index subset
        string t;
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) t += s[i];
        seen.insert(t);
    }
    return seen.size() % MOD;
}

// ---------- Approach 2: Counts by Last Character ⭐ ----------
int distinctSubseqII(const string& s) {
    array<long long, 26> end{};                     // distinct subsequences ending with each letter
    for (char c : s) {
        long long total = 0;
        for (long long e : end) total += e;
        end[c - 'a'] = (total + 1) % MOD;           // overwrite: old ones are re-created by the extension
    }
    long long ans = 0;
    for (long long e : end) ans += e;
    return ans % MOD;
}

// ---------- Driver ----------
int main() {
    vector<string> tests = {"abc", "aba", "aaa", "abab", "z"};
    for (auto& s : tests) {
        cout << "brute  : " << distinctSubseqIIBrute(s) << "\n";
        cout << "byLast : " << distinctSubseqII(s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - array<long long, 26> end{}; zero-initialises 26 counters on the stack.
 * - 1'000'000'007 uses digit separators (C++14).
 * - mask >> i & 1 tests bit i (>> binds tighter than &).
 */
