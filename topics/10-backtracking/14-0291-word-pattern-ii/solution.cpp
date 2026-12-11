/*
 * 0291. Word Pattern II  |  Medium  |  Backtracking  (Premium)
 * Link: https://leetcode.com/problems/word-pattern-ii/
 *
 * Problem: Can s be split into non-empty words so that pattern letters map
 *          one-to-one onto words?
 *
 * Examples:
 *   "abab", "redblueredblue"   -> true
 *   "aaaa", "asdasdasdasd"     -> true
 *   "aabb", "xyzabcxzyabc"     -> false
 *   "ab",   "aa"               -> false
 *   "a",    "x"                -> true
 *   "abba", "dogcatcatdog"     -> true
 *
 * Approaches:
 *   1. Try every cut, then verify            O(C(n-1, m-1) * n) time, O(m + n) space
 *   2. Backtracking with map + used set  ⭐  exponential worst, O(m + n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Try Every Cut, Then Verify ----------
bool cuts(const string& p, const string& s, size_t j, vector<string>& pieces) {
    if (pieces.size() == p.size()) {
        if (j != s.size()) return false;
        unordered_map<char, string> fwd;
        unordered_map<string, char> back;
        for (size_t i = 0; i < p.size(); i++) {
            auto f = fwd.find(p[i]);
            auto b = back.find(pieces[i]);
            if (f != fwd.end() && f->second != pieces[i]) return false;
            if (b != back.end() && b->second != p[i]) return false;
            fwd[p[i]] = pieces[i];
            back[pieces[i]] = p[i];
        }
        return true;
    }
    for (size_t e = j + 1; e <= s.size(); e++) {
        pieces.push_back(s.substr(j, e - j));
        if (cuts(p, s, e, pieces)) return true;
        pieces.pop_back();
    }
    return false;
}

bool wordPatternMatchCuts(const string& pattern, const string& s) {
    vector<string> pieces;
    return cuts(pattern, s, 0, pieces);
}

// ---------- Approach 2: Backtracking with Map + Used Set ⭐ ----------
bool bt(const string& p, size_t i, const string& s, size_t j, unordered_map<char, string>& word,
        unordered_set<string>& used) {
    if (i == p.size()) return j == s.size();
    char c = p[i];
    if (auto it = word.find(c); it != word.end()) {          // mapped: s must continue with it
        const string& w = it->second;
        if (s.compare(j, w.size(), w) != 0) return false;
        return bt(p, i + 1, s, j + w.size(), word, used);
    }
    size_t lettersLeft = p.size() - i - 1;                    // each needs at least 1 char
    for (size_t e = j + 1; e + lettersLeft <= s.size(); e++) {
        string w = s.substr(j, e - j);
        if (used.count(w)) continue;                          // another letter owns this word
        word[c] = w;
        used.insert(w);
        if (bt(p, i + 1, s, e, word, used)) return true;
        word.erase(c);                                        // undo both sides
        used.erase(w);
    }
    return false;
}

bool wordPatternMatch(const string& pattern, const string& s) {
    unordered_map<char, string> word;
    unordered_set<string> used;
    return bt(pattern, 0, s, 0, word, used);
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"abab", "redblueredblue"}, {"aaaa", "asdasdasdasd"}, {"aabb", "xyzabcxzyabc"},
                                          {"ab", "aa"}, {"a", "x"}, {"abba", "dogcatcatdog"}};
    cout << boolalpha;
    for (auto& [p, s] : tests) {
        cout << "cuts: " << wordPatternMatchCuts(p, s) << "\n";
        cout << "bt  : " << wordPatternMatch(p, s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - s.compare(j, len, w) == 0 tests whether w occurs at position j (no allocation).
 * - Two maps (letter -> word, word -> letter) or a map + used set enforce a bijection.
 * - if (auto it = m.find(c); it != m.end()) scopes the iterator to the if.
 */
