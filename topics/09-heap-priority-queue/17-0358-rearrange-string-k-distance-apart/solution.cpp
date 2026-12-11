/*
 * 0358. Rearrange String k Distance Apart  |  Hard  |  Heap / Priority Queue  (Premium)
 * Link: https://leetcode.com/problems/rearrange-string-k-distance-apart/
 *
 * Problem: Rearrange s so equal letters are at least k apart; "" if impossible.
 *          (Any valid answer; ties here go to the smaller letter.)
 *
 * Examples:
 *   "aabbcc",   k=3   -> "abcabc"
 *   "aaabc",    k=3   -> ""
 *   "aaadbbcc", k=2   -> "abacabcd"
 *   "aab",      k=2   -> "aba"
 *   "aa",       k=0   -> "aa"
 *
 * Approaches:
 *   1. Greedy scan of 26 letters per position   O(26 n) time, O(26) space
 *   2. Max-heap + cooldown queue  ⭐            O(n log 26) time, O(26) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Greedy Scan of 26 Letters per Position ----------
string rearrangeStringScan(const string& s, int k) {
    if (k <= 1) return s;
    int n = s.size(), cnt[26] = {}, nextOk[26] = {};
    for (char c : s) cnt[c - 'a']++;
    string out;
    for (int i = 0; i < n; i++) {
        int best = -1;
        for (int c = 0; c < 26; c++)
            if (cnt[c] && nextOk[c] <= i && (best == -1 || cnt[c] > cnt[best])) best = c;
        if (best == -1) return "";             // every remaining letter is still cooling
        out += char('a' + best);
        cnt[best]--;
        nextOk[best] = i + k;
    }
    return out;
}

// ---------- Approach 2: Max-heap + Cooldown Queue ⭐ ----------
string rearrangeString(const string& s, int k) {
    if (k <= 1) return s;
    int cnt[26] = {};
    for (char c : s) cnt[c - 'a']++;
    priority_queue<pair<int, int>> pq;         // (count, -letter): ties -> smaller letter
    for (int i = 0; i < 26; i++)
        if (cnt[i]) pq.push({cnt[i], -i});
    queue<pair<int, int>> cooling;             // (count left, -letter), in placement order
    string out;
    while (!pq.empty()) {
        auto [c, neg] = pq.top();
        pq.pop();
        out += char('a' - neg);
        cooling.push({c - 1, neg});
        if ((int)cooling.size() >= k) {        // front was placed k positions ago
            auto front = cooling.front();
            cooling.pop();
            if (front.first > 0) pq.push(front);
        }
    }
    return out.size() == s.size() ? out : "";  // heap emptied while letters were cooling
}

// ---------- Driver ----------
int main() {
    vector<pair<string, int>> tests = {{"aabbcc", 3}, {"aaabc", 3}, {"aaadbbcc", 2}, {"aab", 2}, {"aa", 0}};
    for (auto& [s, k] : tests) {
        cout << "scan: \"" << rearrangeStringScan(s, k) << "\"\n";
        cout << "heap: \"" << rearrangeString(s, k) << "\"\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - queue<pair<int,int>> is the FIFO cooldown line; front() is the oldest placement.
 * - Storing -letter in a max-heap pair makes ties pop the smaller letter.
 * - int cnt[26] = {}; zero-initialises a local array.
 */
