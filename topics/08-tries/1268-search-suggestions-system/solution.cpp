/*
 * 1268. Search Suggestions System  |  Medium  |  Tries
 * Link: https://leetcode.com/problems/search-suggestions-system/
 *
 * Problem: After each typed character of searchWord, return up to 3 products
 *          (lexicographically smallest) that start with the typed prefix.
 *
 * Examples:
 *   ["mobile","mouse","moneypot","monitor","mousepad"], "mouse"
 *       -> [[mobile,moneypot,monitor],[mobile,moneypot,monitor],[mouse,mousepad],[mouse,mousepad],[mouse,mousepad]]
 *   ["havana"], "havana"   -> [[havana],[havana],[havana],[havana],[havana],[havana]]
 *   ["bags","baggage","banner","box","cloths"], "bags"
 *       -> [[baggage,bags,banner],[baggage,bags,banner],[baggage,bags],[bags]]
 *   ["havana"], "tatiana"  -> [[],[],[],[],[],[],[]]
 *
 * Approaches:
 *   1. Sort + scan per prefix        O(n log n * L + m * n * L) time
 *   2. Trie with top-3 per node      O(n log n * L + total chars) time, O(total chars) space
 *   3. Sort + binary search  ⭐      O(n log n * L + m * L log n) time, O(1) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

bool startsWith(const string& s, const string& p) { return s.compare(0, p.size(), p) == 0; }

// ---------- Approach 1: Sort + Scan Per Prefix ----------
vector<vector<string>> suggestedProductsScan(vector<string> products, const string& searchWord) {
    sort(products.begin(), products.end());
    vector<vector<string>> res;
    string prefix;
    for (char c : searchWord) {
        prefix += c;
        vector<string> cur;
        for (auto& p : products)
            if (cur.size() < 3 && startsWith(p, prefix)) cur.push_back(p);
        res.push_back(cur);
    }
    return res;
}

// ---------- Approach 2: Trie with Top-3 per Node ----------
struct TrieNode {
    TrieNode* next[26] = {};
    vector<string> top;                        // up to 3 smallest words through this node
};

vector<vector<string>> suggestedProductsTrie(vector<string> products, const string& searchWord) {
    sort(products.begin(), products.end());    // sorted insertion: first 3 seen are the smallest
    TrieNode root;
    for (auto& p : products) {
        TrieNode* n = &root;
        for (char c : p) {
            if (!n->next[c - 'a']) n->next[c - 'a'] = new TrieNode();
            n = n->next[c - 'a'];
            if (n->top.size() < 3) n->top.push_back(p);
        }
    }
    vector<vector<string>> res;
    TrieNode* n = &root;
    for (char c : searchWord) {
        n = n ? n->next[c - 'a'] : nullptr;    // once missing, stays missing
        res.push_back(n ? n->top : vector<string>{});
    }
    return res;
}

// ---------- Approach 3: Sort + Binary Search ⭐ ----------
vector<vector<string>> suggestedProducts(vector<string> products, const string& searchWord) {
    sort(products.begin(), products.end());
    vector<vector<string>> res;
    string prefix;
    auto start = products.begin();
    for (char c : searchWord) {
        prefix += c;
        start = lower_bound(start, products.end(), prefix);   // block only moves right
        vector<string> cur;
        for (auto it = start; it != products.end() && cur.size() < 3 && startsWith(*it, prefix); ++it)
            cur.push_back(*it);
        res.push_back(cur);
    }
    return res;
}

// ---------- Driver ----------
string fmt(const vector<vector<string>>& r) {
    string s = "[";
    for (size_t i = 0; i < r.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < r[i].size(); j++) s += (j ? "," : "") + r[i][j];
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<pair<vector<string>, string>> tests = {
        {{"mobile", "mouse", "moneypot", "monitor", "mousepad"}, "mouse"},
        {{"havana"}, "havana"},
        {{"bags", "baggage", "banner", "box", "cloths"}, "bags"},
        {{"havana"}, "tatiana"}};
    for (auto& [products, word] : tests) {
        cout << "scan  : " << fmt(suggestedProductsScan(products, word)) << "\n";
        cout << "trie  : " << fmt(suggestedProductsTrie(products, word)) << "\n";
        cout << "binary: " << fmt(suggestedProducts(products, word)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - s.compare(0, p.size(), p) == 0 is a prefix test without allocating a substring.
 * - lower_bound(start, end, prefix) on sorted strings finds the first word >= prefix.
 * - TrieNode* next[26] = {}; zero-initialises all child pointers.
 * - Passing vector<string> by value lets each approach sort its own copy.
 */
