/*
 * 1987. Number of Unique Good Subsequences  |  Hard  |  1-D Dynamic Programming
 * Link: https://leetcode.com/problems/number-of-unique-good-subsequences/
 *
 * Problem: Count distinct non-empty subsequences of a binary string with no
 *          leading zero ("0" itself is allowed), mod 1e9+7.
 *
 * Examples:
 *   "001"    -> 2
 *   "11"     -> 2
 *   "101"    -> 5
 *   "0"      -> 1
 *   "1100"   -> 7
 *
 * Approaches:
 *   1. Brute force with a set              O(2^n * n) time, O(2^n * n) space
 *   2. Two counters by last character  ⭐   O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

// ---------- Approach 1: Brute Force with a Set ----------
int numberOfUniqueGoodSubsequencesBrute(const string& s) {
    int n = s.size();
    set<string> good;
    for (int mask = 1; mask < (1 << n); mask++) {
        string t;
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) t += s[i];
        if (t == "0" || t[0] == '1') good.insert(t);
    }
    return good.size();
}

// ---------- Approach 2: Two Counters by Last Character ⭐ ----------
int numberOfUniqueGoodSubsequences(const string& binary) {
    long long end0 = 0, end1 = 0;              // distinct good subsequences ending in 0 / 1
    bool hasZero = false;
    for (char c : binary) {
        if (c == '1') end1 = (end0 + end1 + 1) % MOD;   // every one so far + '1', plus "1": overwrite
        else { end0 = (end0 + end1) % MOD; hasZero = true; }
    }
    return (end0 + end1 + hasZero) % MOD;      // the lone "0" counts once
}

// ---------- Driver ----------
int main() {
    vector<string> tests = {"001", "11", "101", "0", "1100"};
    for (auto& s : tests) {
        cout << "brute   : " << numberOfUniqueGoodSubsequencesBrute(s) << "\n";
        cout << "counters: " << numberOfUniqueGoodSubsequences(s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - 1'000'000'007 uses C++14 digit separators for readability.
 * - mask >> i & 1 tests bit i (>> binds tighter than &).
 * - A bool adds as 0 or 1 in arithmetic (end0 + end1 + hasZero).
 */
