/*
 * 1541. Minimum Insertions to Balance a Parentheses String  |  Medium  |  Stack
 * Link: https://leetcode.com/problems/minimum-insertions-to-balance-a-parentheses-string/
 *
 * Problem: Each '(' must be closed by two consecutive ')'. Return the minimum
 *          number of insertions that balance the string.
 *
 * Examples:
 *   "(()))"     -> 1
 *   "())"       -> 0
 *   "))())("    -> 3
 *   "()()))"    -> 3   (lone ')' before a new '(')
 *   ")))))))"   -> 5
 *   "((("       -> 6
 *
 * Approaches:
 *   1. Stack of open brackets      O(n) time, O(n) space
 *   2. Owed-')' counter  ⭐        O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Stack of Open Brackets ----------
int minInsertionsStack(const string& s) {
    stack<char> st;
    int res = 0, n = s.size();
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') { st.push('('); continue; }
        if (i + 1 < n && s[i + 1] == ')') i++;     // consume a "))" pair
        else res++;                                 // insert the missing ')'
        if (!st.empty()) st.pop();
        else res++;                                 // insert a '(' before the pair
    }
    return res + 2 * (int)st.size();
}

// ---------- Approach 2: Owed-')' Counter ⭐ ----------
int minInsertions(const string& s) {
    int need = 0, res = 0;                          // need = ')' still owed
    for (char c : s) {
        if (c == '(') {
            if (need % 2) { res++; need--; }        // a lone ')' can't be split from its pair
            need += 2;
        } else if (--need < 0) {
            res++;                                  // insert '(' before this ')'
            need = 1;                               // that '(' still owes one ')'
        }
    }
    return res + need;
}

// ---------- Driver ----------
int main() {
    vector<string> tests = {"(()))", "())", "))())(", "()()))", ")))))))", "((("};
    for (auto& s : tests) {
        cout << "stack  : " << minInsertionsStack(s) << "\n";
        cout << "counter: " << minInsertions(s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - `else if (--need < 0)` decrements first, then tests the new value.
 * - need % 2 is non-zero (true) when need is odd.
 * - i++ inside a for body skips the next character (consumes the pair).
 */
