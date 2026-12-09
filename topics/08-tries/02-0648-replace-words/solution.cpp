/*
 * 0648. Replace Words  |  Medium  |  Tries
 * Link: https://leetcode.com/problems/replace-words/
 *
 * Problem: Replace each word of a sentence by its shortest prefix that is in
 *          the dictionary of roots (words without a root stay unchanged).
 *
 * Examples:
 *   ["cat","bat","rat"], "the cattle was rattled by the battery"  -> "the cat was rat by the bat"
 *   ["a","b","c"], "aadsfasf absbs bbab cadsfafs"                 -> "a a b c"
 *   ["a","aa","aaa"], "aaaa aa"                                   -> "a a"
 *   ["cat"], "ca cat"                                             -> "ca cat"
 *
 * Approaches:
 *   1. Hash set of roots, test each prefix   O(sum L * min(L, R)) time, O(D) space
 *   2. Trie  ⭐                              O(D + S) time, O(D) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Hash Set of Roots, Test Each Prefix ----------
string replaceWordsSet(const vector<string>& dictionary, const string& sentence) {
    unordered_set<string> roots(dictionary.begin(), dictionary.end());
    size_t maxLen = 0;
    for (auto& r : dictionary) maxLen = max(maxLen, r.size());
    stringstream ss(sentence);
    string word, out;
    while (ss >> word) {
        string rep = word;
        for (size_t len = 1; len <= min(word.size(), maxLen); len++)
            if (roots.count(word.substr(0, len))) {     // shortest first
                rep = word.substr(0, len);
                break;
            }
        out += (out.empty() ? "" : " ") + rep;
    }
    return out;
}

// ---------- Approach 2: Trie ⭐ ----------
struct TrieNode {
    TrieNode* next[26] = {};
    bool end = false;                          // a root ends here
};

string replaceWords(const vector<string>& dictionary, const string& sentence) {
    TrieNode root;
    for (auto& r : dictionary) {
        TrieNode* n = &root;
        for (char c : r) {
            if (!n->next[c - 'a']) n->next[c - 'a'] = new TrieNode();
            n = n->next[c - 'a'];
        }
        n->end = true;
    }
    stringstream ss(sentence);
    string word, out;
    while (ss >> word) {
        TrieNode* n = &root;
        string rep = word;
        for (size_t i = 0; i < word.size(); i++) {
            n = n->next[word[i] - 'a'];
            if (!n) break;                     // no root matches: keep the word
            if (n->end) {                      // first mark = shortest root
                rep = word.substr(0, i + 1);
                break;
            }
        }
        out += (out.empty() ? "" : " ") + rep;
    }
    return out;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<string>, string>> tests = {
        {{"cat", "bat", "rat"}, "the cattle was rattled by the battery"},
        {{"a", "b", "c"}, "aadsfasf absbs bbab cadsfafs"},
        {{"a", "aa", "aaa"}, "aaaa aa"},
        {{"cat"}, "ca cat"}};
    for (auto& [dict, s] : tests) {
        cout << "set : " << replaceWordsSet(dict, s) << "\n";
        cout << "trie: " << replaceWords(dict, s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - stringstream ss(s); while (ss >> word) splits on whitespace.
 * - unordered_set<string> roots(v.begin(), v.end()) builds a set from a vector.
 * - (out.empty() ? "" : " ") + rep works because rep is a std::string.
 */
