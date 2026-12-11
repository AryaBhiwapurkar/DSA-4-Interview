/*
 * 0126. Word Ladder II  |  Hard  |  Graphs
 * Link: https://leetcode.com/problems/word-ladder-ii/
 *
 * Problem: All shortest one-letter-change sequences from beginWord to endWord,
 *          every intermediate word in the list. [] if none.
 *
 * Examples (paths printed sorted):
 *   "hit" -> "cog", [hot,dot,dog,lot,log,cog]  -> [[hit,hot,dot,dog,cog],[hit,hot,lot,log,cog]]
 *   "hit" -> "cog", [hot,dot,dog,lot,log]      -> []
 *   "a"   -> "c",   [a,b,c]                    -> [[a,c]]
 *   "red" -> "tax", [ted,tex,red,tax,tad,den,rex,pee]
 *        -> [[red,rex,tex,tax],[red,ted,tad,tax],[red,ted,tex,tax]]
 *
 * Approaches:
 *   1. BFS of whole paths                       O(N*L*26*P) time, O(P*L) space
 *   2. Level BFS + parents map + backtrack  ⭐  O(N*L*26 + output) time, O(N*L) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Paths = vector<vector<string>>;

// ---------- Approach 1: BFS of Whole Paths ----------
Paths findLaddersPaths(const string& beginWord, const string& endWord, const vector<string>& wordList) {
    unordered_set<string> dict(wordList.begin(), wordList.end());
    Paths res;
    if (!dict.count(endWord)) return res;
    dict.erase(beginWord);
    queue<vector<string>> q;
    q.push({beginWord});
    while (!q.empty() && res.empty()) {
        unordered_set<string> usedThisLevel;
        for (int sz = q.size(); sz > 0; sz--) {
            vector<string> path = q.front();
            q.pop();
            string w = path.back();
            for (size_t i = 0; i < w.size(); i++) {
                char orig = w[i];
                for (char c = 'a'; c <= 'z'; c++) {
                    if (c == orig) continue;
                    w[i] = c;
                    if (!dict.count(w)) continue;
                    vector<string> next = path;
                    next.push_back(w);
                    if (w == endWord) res.push_back(next);
                    else q.push(next);
                    usedThisLevel.insert(w);
                }
                w[i] = orig;
            }
        }
        for (auto& w : usedThisLevel) dict.erase(w);   // remove only after the whole level
    }
    sort(res.begin(), res.end());
    return res;
}

// ---------- Approach 2: Level BFS + Parents Map + Backtrack ⭐ ----------
Paths findLadders(const string& beginWord, const string& endWord, const vector<string>& wordList) {
    unordered_set<string> dict(wordList.begin(), wordList.end());
    if (!dict.count(endWord)) return {};
    unordered_map<string, vector<string>> parents;
    unordered_set<string> level{beginWord};
    bool found = false;
    while (!level.empty() && !found) {
        for (auto& w : level) dict.erase(w);         // this level is settled; next level stays open
        unordered_set<string> next;
        for (const string& word : level) {
            string w = word;
            for (size_t i = 0; i < w.size(); i++) {
                char orig = w[i];
                for (char c = 'a'; c <= 'z'; c++) {
                    if (c == orig) continue;
                    w[i] = c;
                    if (!dict.count(w)) continue;
                    parents[w].push_back(word);        // may collect several parents
                    next.insert(w);
                    if (w == endWord) found = true;
                }
                w[i] = orig;
            }
        }
        level = next;
    }
    Paths res;
    if (!found) return res;
    vector<string> path{endWord};
    function<void(const string&)> dfs = [&](const string& w) {
        if (w == beginWord) {
            res.emplace_back(path.rbegin(), path.rend());   // path was built end -> begin
            return;
        }
        for (auto& p : parents[w]) {
            path.push_back(p);
            dfs(p);
            path.pop_back();
        }
    };
    dfs(endWord);
    sort(res.begin(), res.end());
    return res;
}

// ---------- Driver ----------
string str(const Paths& ps) {
    string s = "[";
    for (size_t i = 0; i < ps.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < ps[i].size(); j++) s += (j ? "," : "") + ps[i][j];
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<tuple<string, string, vector<string>>> tests = {
        {"hit", "cog", {"hot", "dot", "dog", "lot", "log", "cog"}},
        {"hit", "cog", {"hot", "dot", "dog", "lot", "log"}},
        {"a", "c", {"a", "b", "c"}},
        {"red", "tax", {"ted", "tex", "red", "tax", "tad", "den", "rex", "pee"}}};
    for (auto& [b, e, words] : tests) {
        cout << "paths  : " << str(findLaddersPaths(b, e, words)) << "\n";
        cout << "parents: " << str(findLadders(b, e, words)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - res.emplace_back(path.rbegin(), path.rend()) builds a reversed copy in place.
 * - function<void(const string&)> allows a recursive lambda that captures by reference.
 * - Mutate w[i] in place, then restore orig: no new string per letter tried.
 */
