/*
 * 0524. Longest Word in Dictionary through Deleting  |  Medium  |  Two Pointers
 * Link: https://leetcode.com/problems/longest-word-in-dictionary-through-deleting/
 *
 * Problem: Longest dictionary word that is a subsequence of s; ties -> smallest; none -> "".
 *
 * Examples:
 *   "abpcplea", ["ale","apple","monkey","plea"]   -> "apple"
 *   "abpcplea", ["a","b","c"]                     -> "a"
 *   "bab",      ["ba","ab","a","b"]               -> "ab"
 *   "abc",      ["abd","x"]                       -> ""
 *
 * Approaches:
 *   1. Sort, then take the first match     O(n log n * L + n * |s|) time
 *   2. One pass with a running best  ⭐    O(n * (|s| + L)) time, O(1) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

bool isSubseq(const string& w, const string& s) {
    size_t j = 0;
    for (size_t i = 0; i < s.size() && j < w.size(); i++)
        if (s[i] == w[j]) j++;                 // advance in w only on a match
    return j == w.size();
}

// ---------- Approach 1: Sort, Then Take the First Match ----------
string findLongestWordSorted(const string& s, vector<string> dict) {
    sort(dict.begin(), dict.end(), [](const string& a, const string& b) {
        return a.size() != b.size() ? a.size() > b.size() : a < b;   // longer first, then smaller
    });
    for (auto& w : dict)
        if (isSubseq(w, s)) return w;
    return "";
}

// ---------- Approach 2: One Pass with a Running Best ⭐ ----------
string findLongestWord(const string& s, const vector<string>& dictionary) {
    string best;
    for (auto& w : dictionary) {
        bool better = w.size() > best.size() || (w.size() == best.size() && w < best);
        if (better && isSubseq(w, s)) best = w;   // cheap tie-break first, then the O(|s|) check
    }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<pair<string, vector<string>>> tests = {{"abpcplea", {"ale", "apple", "monkey", "plea"}},
                                                  {"abpcplea", {"a", "b", "c"}},
                                                  {"bab", {"ba", "ab", "a", "b"}},
                                                  {"abc", {"abd", "x"}}};
    for (auto& [s, d] : tests) {
        cout << "sorted : \"" << findLongestWordSorted(s, d) << "\"\n";
        cout << "oneBest: \"" << findLongestWord(s, d) << "\"\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Comparator "a.size() != b.size() ? a.size() > b.size() : a < b" sorts by two keys.
 * - Taking dict by value lets Approach 1 sort a copy without touching the caller's vector.
 * - Strings compare lexicographically with < directly.
 */
