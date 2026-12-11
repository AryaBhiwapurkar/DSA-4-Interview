/*
 * 0642. Design Search Autocomplete System  |  Hard  |  Tries  (Premium)
 * Link: https://leetcode.com/problems/design-search-autocomplete-system/
 *
 * Problem: input(c): for a normal char, return the top 3 historical sentences
 *          with the typed prefix (count desc, then ASCII); for '#', store the
 *          typed sentence (+1 count), reset, return [].
 *
 * Examples (operation replay):
 *   ["i love you","island","iroman","i love leetcode"], [5,3,2,2]; input i, ' ', a, #
 *     -> [null,["i love you","island","i love leetcode"],["i love you","i love leetcode"],[],[]]
 *   ["ab","ac"], [2,2]; input a, #, a
 *     -> [null,["ab","ac"],[],["ab","ac","a"]]
 *   ["abc"], [1]; input a, b, c, #, a, b
 *     -> [null,["abc"],["abc"],["abc"],[],["abc"],["abc"]]
 *
 * Approaches:
 *   1. Hash map + scan                      O(N*L + N log N) per keystroke
 *   2. Trie + cursor + per-node counts  ⭐  O(S log S) per keystroke, O(L) per '#'   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

vector<string> top3(const unordered_map<string, int>& m) {
    vector<pair<int, string>> v;
    for (auto& [s, c] : m) v.push_back({-c, s});   // (-count, text) sorts in answer order
    sort(v.begin(), v.end());
    vector<string> res;
    for (size_t i = 0; i < v.size() && i < 3; i++) res.push_back(v[i].second);
    return res;
}

// ---------- Approach 1: Hash Map + Scan ----------
class AutocompleteSystemScan {
    unordered_map<string, int> cnt;
    string typed;
public:
    AutocompleteSystemScan(const vector<string>& sentences, const vector<int>& times) {
        for (size_t i = 0; i < sentences.size(); i++) cnt[sentences[i]] += times[i];
    }
    vector<string> input(char c) {
        if (c == '#') { cnt[typed]++; typed.clear(); return {}; }
        typed += c;
        unordered_map<string, int> match;
        for (auto& [s, k] : cnt)
            if (s.compare(0, typed.size(), typed) == 0) match[s] = k;
        return top3(match);
    }
};

// ---------- Approach 2: Trie + Cursor + Per-node Counts ⭐ ----------
class AutocompleteSystem {
    struct Node {
        unordered_map<char, Node*> next;
        unordered_map<string, int> counts;     // every sentence passing through this node
    };
    Node* root = new Node();
    Node* cur;                                  // node of the typed prefix; nullptr = dead
    string typed;

    void add(const string& s, int k) {
        Node* n = root;
        for (char c : s) {
            if (!n->next.count(c)) n->next[c] = new Node();
            n = n->next[c];
            n->counts[s] += k;
        }
    }
public:
    AutocompleteSystem(const vector<string>& sentences, const vector<int>& times) : cur(root) {
        for (size_t i = 0; i < sentences.size(); i++) add(sentences[i], times[i]);
    }
    vector<string> input(char c) {
        if (c == '#') { add(typed, 1); typed.clear(); cur = root; return {}; }
        typed += c;
        if (cur) {
            auto it = cur->next.find(c);
            cur = it == cur->next.end() ? nullptr : it->second;   // once dead, stays dead
        }
        return cur ? top3(cur->counts) : vector<string>{};
    }
};

// ---------- Driver ----------
string str(const vector<string>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ",\"" : "\"") + v[i] + "\"";
    return s + "]";
}

template <class T> string replay(const vector<string>& sent, const vector<int>& times, const string& keys) {
    T sys(sent, times);
    string out = "[null";
    for (char c : keys) out += "," + str(sys.input(c));
    return out + "]";
}

int main() {
    vector<tuple<vector<string>, vector<int>, string>> tests = {
        {{"i love you", "island", "iroman", "i love leetcode"}, {5, 3, 2, 2}, "i a#"},
        {{"ab", "ac"}, {2, 2}, "a#a"},
        {{"abc"}, {1}, "abc#ab"}};
    for (auto& [s, t, k] : tests) {
        cout << "scan: " << replay<AutocompleteSystemScan>(s, t, k) << "\n";
        cout << "trie: " << replay<AutocompleteSystem>(s, t, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Sorting pair<int,string> with -count gives "count desc, text asc" without a custom comparator.
 * - s.compare(0, p.size(), p) == 0 is a prefix test (C++20 has starts_with).
 * - A template replay<T> runs the same operation sequence on both implementations.
 */
