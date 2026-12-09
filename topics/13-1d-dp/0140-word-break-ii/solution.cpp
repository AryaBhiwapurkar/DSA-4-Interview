/*
 * 0140. Word Break II  |  Hard  |  1-D Dynamic Programming
 * Link: https://leetcode.com/problems/word-break-ii/
 *
 * Problem: All ways to split s into dictionary words (reusable), as space-joined sentences.
 *
 * Examples (printed sorted):
 *   "catsanddog", [cat,cats,and,sand,dog]                 -> [cat sand dog, cats and dog]
 *   "pineapplepenapple", [apple,pen,applepen,pine,pineapple]
 *                         -> [pine apple pen apple, pine applepen apple, pineapple pen apple]
 *   "catsandog", [cats,dog,sand,and,cat]                  -> []
 *   "aaa", [a,aa]                                         -> [a a a, a aa, aa a]
 *
 * Approaches:
 *   1. Plain backtracking          O(2^n * n) time, O(n) extra space
 *   2. Memoized DFS on index  ⭐   O(n^2 + output) splits, O(output) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Plain Backtracking ----------
void bt(const string& s, int i, const unordered_set<string>& dict, vector<string>& path, vector<string>& out) {
    if (i == (int)s.size()) {
        string t;
        for (auto& w : path) t += (t.empty() ? "" : " ") + w;
        out.push_back(t);
        return;
    }
    for (int j = i + 1; j <= (int)s.size(); j++) {
        string w = s.substr(i, j - i);
        if (!dict.count(w)) continue;
        path.push_back(w);
        bt(s, j, dict, path, out);
        path.pop_back();
    }
}

vector<string> wordBreakBacktrack(const string& s, const vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    vector<string> path, out;
    bt(s, 0, dict, path, out);
    return out;
}

// ---------- Approach 2: Memoized DFS on the Index ⭐ ----------
vector<string> wordBreak(const string& s, const vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = s.size();
    unordered_map<int, vector<string>> memo;
    function<const vector<string>&(int)> solve = [&](int i) -> const vector<string>& {
        auto it = memo.find(i);
        if (it != memo.end()) return it->second;
        vector<string> res;
        if (i == n) res.push_back("");          // one empty sentence, not none
        for (int j = i + 1; j <= n; j++) {
            string w = s.substr(i, j - i);
            if (!dict.count(w)) continue;
            for (auto& t : solve(j)) res.push_back(t.empty() ? w : w + " " + t);
        }
        return memo[i] = move(res);              // failures are cached too
    };
    return solve(0);
}

// ---------- Driver ----------
string str(vector<string> v) {
    sort(v.begin(), v.end());
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ", " : "") + v[i];
    return s + "]";
}

int main() {
    vector<pair<string, vector<string>>> tests = {
        {"catsanddog", {"cat", "cats", "and", "sand", "dog"}},
        {"pineapplepenapple", {"apple", "pen", "applepen", "pine", "pineapple"}},
        {"catsandog", {"cats", "dog", "sand", "and", "cat"}},
        {"aaa", {"a", "aa"}}};
    for (auto& [s, d] : tests) {
        cout << "backtrack: " << str(wordBreakBacktrack(s, d)) << "\n";
        cout << "memo     : " << str(wordBreak(s, d)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - function<const vector<string>&(int)> lets a recursive lambda return a reference into the memo.
 * - memo[i] = move(res) stores without copying the vector of strings.
 * - unordered_set<string> dict(v.begin(), v.end()) builds the lookup set from the word list.
 */
