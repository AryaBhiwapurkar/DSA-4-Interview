/*
 * 1055. Shortest Way to Form String  |  Medium  |  Two Pointers  (Premium)
 * Link: https://leetcode.com/problems/shortest-way-to-form-string/
 *
 * Problem: Fewest subsequences of source concatenating to target (-1 if impossible).
 *
 * Examples:
 *   "abc", "abcbc"   -> 2
 *   "abc", "acdbc"   -> -1
 *   "xyz", "xzyxz"   -> 3
 *   "abc", "abc"     -> 1
 *   "a",   "aaaa"    -> 4
 *
 * Approaches:
 *   1. Greedy passes  ⭐            O(|source| * |target|) time, O(1) space   <- go-to
 *   2. Next-occurrence table        O(26 |source| + |target|) time, O(26 |source|) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Greedy Passes ⭐ ----------
int shortestWay(const string& source, const string& target) {
    int passes = 0;
    size_t j = 0;
    while (j < target.size()) {
        size_t before = j;
        for (char c : source)
            if (j < target.size() && c == target[j]) j++;   // take every match greedily
        if (j == before) return -1;            // no progress: target[j] not in source
        passes++;
    }
    return passes;
}

// ---------- Approach 2: Next-occurrence Table ----------
int shortestWayTable(const string& source, const string& target) {
    int n = source.size();
    vector<array<int, 26>> nxt(n + 1);
    nxt[n].fill(-1);
    for (int i = n - 1; i >= 0; i--) {         // nxt[i][c] = first index >= i holding c
        nxt[i] = nxt[i + 1];
        nxt[i][source[i] - 'a'] = i;
    }
    int passes = 1, i = 0;
    for (char c : target) {
        if (nxt[0][c - 'a'] == -1) return -1;  // letter absent from source
        if (nxt[i][c - 'a'] == -1) { passes++; i = 0; }   // start a new pass
        i = nxt[i][c - 'a'] + 1;
    }
    return passes;
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"abc", "abcbc"}, {"abc", "acdbc"}, {"xyz", "xzyxz"}, {"abc", "abc"}, {"a", "aaaa"}};
    for (auto& [s, t] : tests) {
        cout << "greedy: " << shortestWay(s, t) << "\n";
        cout << "table : " << shortestWayTable(s, t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<array<int, 26>> stores a fixed 26-slot row per index; nxt[i] = nxt[i + 1] copies a row.
 * - arr.fill(-1) sets every slot of a std::array.
 * - Build "next occurrence" tables right to left so each row starts from the one after it.
 */
