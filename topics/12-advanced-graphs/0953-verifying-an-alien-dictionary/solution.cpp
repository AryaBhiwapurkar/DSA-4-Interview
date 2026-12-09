/*
 * 0953. Verifying an Alien Dictionary  |  Easy  |  Advanced Graphs
 * Link: https://leetcode.com/problems/verifying-an-alien-dictionary/
 *
 * Problem: Are the words sorted under the given alien alphabet order?
 *
 * Examples:
 *   ["hello","leetcode"],      "hlabcdefgijkmnopqrstuvwxyz"   -> true
 *   ["word","world","row"],    "worldabcefghijkmnpqstuvxyz"   -> false
 *   ["apple","app"],           "abcdefghijklmnopqrstuvwxyz"   -> false
 *   ["app","apple"],           "abcdefghijklmnopqrstuvwxyz"   -> true
 *   ["a"],                     "zyxwvutsrqponmlkjihgfedcba"   -> true
 *
 * Approaches:
 *   1. Translate to normal letters, then compare   O(total) time, O(total) space
 *   2. Adjacent-pair comparison  ⭐                O(total) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Translate to Normal Letters, Then Compare ----------
bool isAlienSortedTranslate(const vector<string>& words, const string& order) {
    int rank[26];
    for (int i = 0; i < 26; i++) rank[order[i] - 'a'] = i;
    vector<string> t;
    for (auto& w : words) {
        string s;
        for (char c : w) s += char('a' + rank[c - 'a']);   // alien letter -> normal letter of same rank
        t.push_back(s);
    }
    return is_sorted(t.begin(), t.end());
}

// ---------- Approach 2: Adjacent-pair Comparison ⭐ ----------
bool isAlienSorted(const vector<string>& words, const string& order) {
    int rank[26];
    for (int i = 0; i < 26; i++) rank[order[i] - 'a'] = i;
    for (size_t k = 0; k + 1 < words.size(); k++) {
        const string &a = words[k], &b = words[k + 1];
        size_t i = 0;
        while (i < a.size() && i < b.size() && a[i] == b[i]) i++;
        if (i == a.size() || i == b.size()) {
            if (a.size() > b.size()) return false;   // longer word can't precede its prefix
        } else if (rank[a[i] - 'a'] > rank[b[i] - 'a']) {
            return false;                       // first differing letter decides
        }
    }
    return true;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<string>, string>> tests = {{{"hello", "leetcode"}, "hlabcdefgijkmnopqrstuvwxyz"},
                                                  {{"word", "world", "row"}, "worldabcefghijkmnpqstuvxyz"},
                                                  {{"apple", "app"}, "abcdefghijklmnopqrstuvwxyz"},
                                                  {{"app", "apple"}, "abcdefghijklmnopqrstuvwxyz"},
                                                  {{"a"}, "zyxwvutsrqponmlkjihgfedcba"}};
    cout << boolalpha;
    for (auto& [w, o] : tests) {
        cout << "translate: " << isAlienSortedTranslate(w, o) << "\n";
        cout << "pairs    : " << isAlienSorted(w, o) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - int rank[26]; rank[order[i] - 'a'] = i; inverts the order string into a lookup table.
 * - is_sorted(begin, end) checks a range is non-decreasing.
 * - const string &a = ..., &b = ...; binds two references in one declaration (note the second &).
 */
