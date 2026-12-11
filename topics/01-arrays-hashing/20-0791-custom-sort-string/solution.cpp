/*
 * 0791. Custom Sort String  |  Medium  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/custom-sort-string/
 *
 * Problem: Permute s so its letters follow the custom order string; letters not
 *          in order can go anywhere (here: at the end, in s's original order).
 *
 * Examples:
 *   order="cba",   s="abcd"   -> cbad
 *   order="bcafg", s="abcd"   -> bcad
 *   order="kqep",  s="pekeq"  -> kqeep
 *   order="abc",   s="xyz"    -> xyz
 *   order="ab",    s="bbaa"   -> aabb
 *
 * Approaches:
 *   1. Sort with a rank comparator    O(n log n) time, O(n) space
 *   2. Count and emit  ⭐             O(n + 26) time, O(26) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Sort with a Rank Comparator ----------
string customSortStringSort(const string& order, string s) {
    int rank[26];
    fill(rank, rank + 26, 26);                       // letters not in order rank last
    for (int i = 0; i < (int)order.size(); i++) rank[order[i] - 'a'] = i;
    stable_sort(s.begin(), s.end(), [&](char a, char b) { return rank[a - 'a'] < rank[b - 'a']; });
    return s;
}

// ---------- Approach 2: Count and Emit ⭐ ----------
string customSortString(const string& order, const string& s) {
    int cnt[26] = {0};
    for (char c : s) cnt[c - 'a']++;
    string out;
    for (char c : order) {
        out.append(cnt[c - 'a'], c);                 // c repeated count times
        cnt[c - 'a'] = 0;
    }
    for (char c : s)
        if (cnt[c - 'a']) out += c;                  // leftovers, original order
    return out;
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"cba", "abcd"}, {"bcafg", "abcd"}, {"kqep", "pekeq"}, {"abc", "xyz"}, {"ab", "bbaa"}};
    for (auto& [order, s] : tests) {
        cout << "sort : " << customSortStringSort(order, s) << "\n";
        cout << "count: " << customSortString(order, s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - int cnt[26] = {0}; zero-initialises a fixed array of letter counts.
 * - out.append(k, c) appends character c k times.
 * - stable_sort keeps equal-rank letters in their original order (sort doesn't promise that).
 */
