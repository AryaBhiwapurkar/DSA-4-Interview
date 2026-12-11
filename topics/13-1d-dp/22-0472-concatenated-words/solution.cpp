/*
 * 0472. Concatenated Words  |  Hard  |  1-D Dynamic Programming
 * Link: https://leetcode.com/problems/concatenated-words/
 *
 * Problem: Words that are a concatenation of >= 2 shorter words from the same list.
 *
 * Examples (printed sorted):
 *   [cat,cats,catsdogcats,dog,dogcatsdog,hippopotamuses,rat,ratcatdogcat]
 *                                        -> [catsdogcats, dogcatsdog, ratcatdogcat]
 *   [cat,dog,catdog]                     -> [catdog]
 *   [a,aa,aaa,b]                         -> [aa, aaa]
 *   [abc,def]                            -> []
 *
 * Approaches:
 *   1. Word Break against all other words    O(n * L^3) time, O(n * L) space
 *   2. Sort by length + Word Break  ⭐       O(n log n + n * L^3) time, O(n * L) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// dp[i] = w[0..i) splits into dict words; if forbidWhole, the single piece w itself is not allowed.
bool canSplit(const string& w, const unordered_set<string>& dict, bool forbidWhole) {
    int L = w.size();
    if (L == 0) return false;
    vector<bool> dp(L + 1, false);
    dp[0] = true;
    for (int i = 1; i <= L; i++)
        for (int j = 0; j < i && !dp[i]; j++) {
            if (forbidWhole && j == 0 && i == L) continue;   // need at least two pieces
            if (dp[j] && dict.count(w.substr(j, i - j))) dp[i] = true;
        }
    return dp[L];
}

// ---------- Approach 1: Word Break Against All Other Words ----------
vector<string> findAllConcatenatedWordsInADictAll(const vector<string>& words) {
    unordered_set<string> dict(words.begin(), words.end());
    vector<string> res;
    for (auto& w : words)
        if (canSplit(w, dict, true)) res.push_back(w);
    return res;
}

// ---------- Approach 2: Sort by Length + Word Break ⭐ ----------
vector<string> findAllConcatenatedWordsInADict(vector<string> words) {
    sort(words.begin(), words.end(), [](const string& a, const string& b) { return a.size() < b.size(); });
    unordered_set<string> seen;                  // only strictly shorter words (or equal-length others)
    vector<string> res;
    for (auto& w : words) {
        if (canSplit(w, seen, false)) res.push_back(w);   // seen never contains w itself
        seen.insert(w);
    }
    return res;
}

// ---------- Driver ----------
string str(vector<string> v) {
    sort(v.begin(), v.end());
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ", " : "") + v[i];
    return s + "]";
}

int main() {
    vector<vector<string>> tests = {
        {"cat", "cats", "catsdogcats", "dog", "dogcatsdog", "hippopotamuses", "rat", "ratcatdogcat"},
        {"cat", "dog", "catdog"},
        {"a", "aa", "aaa", "b"},
        {"abc", "def"}};
    for (auto& w : tests) {
        cout << "allWords: " << str(findAllConcatenatedWordsInADictAll(w)) << "\n";
        cout << "sorted  : " << str(findAllConcatenatedWordsInADict(w)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - sort with a lambda comparing a.size() < b.size() orders words by length.
 * - Taking `vector<string> words` by value lets the function sort its own copy.
 * - The `&& !dp[i]` in the loop condition stops scanning splits once one works.
 */
