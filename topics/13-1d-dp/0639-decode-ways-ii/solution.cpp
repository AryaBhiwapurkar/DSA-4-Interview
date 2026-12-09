/*
 * 0639. Decode Ways II  |  Hard  |  1-D Dynamic Programming
 * Link: https://leetcode.com/problems/decode-ways-ii/
 *
 * Problem: Count decodings (A=1..Z=26) of digits plus '*' (= any of 1-9), mod 1e9+7.
 *
 * Examples:
 *   "*"     -> 9
 *   "1*"    -> 18
 *   "2*"    -> 15
 *   "**"    -> 96
 *   "*1"    -> 11
 *   "*0"    -> 2
 *   "0"     -> 0
 *
 * Approaches:
 *   1. Memoized recursion on index       O(n) time, O(n) space
 *   2. Rolling two-variable DP  ⭐       O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

long long one(char c) {                      // ways to read c as a single letter
    if (c == '*') return 9;
    return c == '0' ? 0 : 1;
}

long long two(char a, char b) {              // ways to read "ab" as a letter 10..26
    if (a == '*' && b == '*') return 15;     // 11-19, 21-26
    if (a == '*') return b <= '6' ? 2 : 1;   // 1b and 2b, or only 1b
    if (b == '*') return a == '1' ? 9 : a == '2' ? 6 : 0;
    int v = (a - '0') * 10 + (b - '0');
    return v >= 10 && v <= 26 ? 1 : 0;
}

// ---------- Approach 1: Memoized Recursion on the Index ----------
int numDecodingsMemo(const string& s) {
    int n = s.size();
    vector<long long> memo(n + 1, -1);
    function<long long(int)> ways = [&](int i) -> long long {
        if (i == n) return 1;
        if (memo[i] != -1) return memo[i];
        long long r = one(s[i]) * ways(i + 1) % MOD;
        if (i + 1 < n) r = (r + two(s[i], s[i + 1]) * ways(i + 2)) % MOD;
        return memo[i] = r;
    };
    return ways(0);
}

// ---------- Approach 2: Rolling Two-variable DP ⭐ ----------
int numDecodings(const string& s) {
    long long prev2 = 1, prev1 = one(s[0]);  // dp[0], dp[1]
    for (size_t i = 1; i < s.size(); i++) {
        long long cur = (one(s[i]) * prev1 + two(s[i - 1], s[i]) * prev2) % MOD;   // fits in long long
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

// ---------- Driver ----------
int main() {
    for (string s : {"*", "1*", "2*", "**", "*1", "*0", "0"}) {
        cout << "memo   : " << numDecodingsMemo(s) << "\n";
        cout << "rolling: " << numDecodings(s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - 1'000'000'007 uses C++14 digit separators for readability.
 * - Chained ternary a == '1' ? 9 : a == '2' ? 6 : 0 picks one of three cases.
 * - Keep counts in long long: 9 * (1e9+7) still fits before taking % MOD.
 */
