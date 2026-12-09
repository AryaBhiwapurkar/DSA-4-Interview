/*
 * 0767. Reorganize String  |  Medium  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/reorganize-string/
 *
 * Problem: Rearrange s so no two adjacent letters are equal; "" if impossible.
 *          (Any valid answer is accepted; ties here go to the smaller letter.)
 *
 * Examples:
 *   "aab"     -> "aba"
 *   "aaab"    -> ""
 *   "vvvlo"   -> "vlvov"
 *   "a"       -> "a"
 *   "aa"      -> ""
 *
 * Approaches:
 *   1. Max-heap, pop two  ⭐   O(n log 26) time, O(26) space   <- go-to
 *   2. Even-index fill         O(n + 26) time, O(26) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Max-heap, Pop Two ⭐ ----------
string reorganizeString(const string& s) {
    int cnt[26] = {};
    for (char c : s) cnt[c - 'a']++;
    priority_queue<pair<int, int>> pq;         // (count, -letter): ties -> smaller letter
    for (int i = 0; i < 26; i++)
        if (cnt[i]) pq.push({cnt[i], -i});
    string out;
    while (pq.size() >= 2) {
        auto [c1, a] = pq.top(); pq.pop();
        auto [c2, b] = pq.top(); pq.pop();
        out += char('a' - a);
        out += char('a' - b);                  // two different letters side by side
        if (--c1) pq.push({c1, a});
        if (--c2) pq.push({c2, b});
    }
    if (!pq.empty()) {
        auto [c, a] = pq.top();
        if (c > 1) return "";                  // would have to touch itself
        out += char('a' - a);
    }
    return out;
}

// ---------- Approach 2: Even-Index Fill ----------
string reorganizeStringEven(const string& s) {
    int n = s.size(), cnt[26] = {};
    for (char c : s) cnt[c - 'a']++;
    int top = max_element(cnt, cnt + 26) - cnt;    // first max = smallest letter on ties
    if (cnt[top] > (n + 1) / 2) return "";
    string out(n, ' ');
    int idx = 0;
    auto place = [&](int letter) {
        while (cnt[letter]--) {
            if (idx >= n) idx = 1;             // evens full: continue on odds
            out[idx] = 'a' + letter;
            idx += 2;
        }
    };
    place(top);                                // most frequent first, on evens
    for (int i = 0; i < 26; i++)
        if (i != top) place(i);
    return out;
}

// ---------- Driver ----------
int main() {
    for (string s : {"aab", "aaab", "vvvlo", "a", "aa"}) {
        cout << "heap: \"" << reorganizeString(s) << "\"\n";
        cout << "even: \"" << reorganizeStringEven(s) << "\"\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<pair<int,int>> is a max-heap ordered by first, then second.
 * - Storing -letter makes ties pop the smaller letter first.
 * - max_element(cnt, cnt + 26) - cnt gives the index of the first maximum.
 * - while (cnt[x]--) runs cnt[x] times and leaves it at -1 (fine: never read again).
 */
