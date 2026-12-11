/*
 * 0721. Accounts Merge  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/accounts-merge/
 *
 * Problem: Accounts = [name, emails...]. Accounts sharing an email belong to one
 *          person. Return each person as [name, sorted emails] (printed sorted).
 *
 * Examples:
 *   [["John","johnsmith@mail.com","john_newyork@mail.com"],["John","johnsmith@mail.com","john00@mail.com"],
 *    ["Mary","mary@mail.com"],["John","johnnybravo@mail.com"]]
 *     -> [["John","john00@mail.com","john_newyork@mail.com","johnsmith@mail.com"],["John","johnnybravo@mail.com"],["Mary","mary@mail.com"]]
 *   [["Gabe","Gabe0@m.co","Gabe3@m.co","Gabe1@m.co"],["Kevin","Kevin3@m.co","Kevin5@m.co","Kevin0@m.co"],
 *    ["Ethan","Ethan5@m.co","Ethan4@m.co","Ethan0@m.co"],["Hanzo","Hanzo3@m.co","Hanzo1@m.co","Hanzo0@m.co"],
 *    ["Fern","Fern5@m.co","Fern1@m.co","Fern0@m.co"]]
 *     -> each account with its emails sorted (no merges)
 *   [["A","a","b"],["A","c","d"],["A","b","c"]]   -> [["A","a","b","c","d"]]   (merge through a third account)
 *
 * Approaches:
 *   1. DFS on the email graph          O(E log E) time, O(E) space
 *   2. Union-Find over accounts  ⭐    O(E log E) time, O(E) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Accounts = vector<vector<string>>;

Accounts sortedResult(Accounts res) {          // LeetCode accepts any order; sort for stable printing
    sort(res.begin(), res.end());
    return res;
}

// ---------- Approach 1: DFS on the Email Graph ----------
Accounts accountsMergeDFS(const Accounts& accounts) {
    unordered_map<string, vector<string>> adj;
    unordered_map<string, string> name;
    for (auto& acc : accounts)
        for (size_t i = 1; i < acc.size(); i++) {
            name[acc[i]] = acc[0];
            adj[acc[1]].push_back(acc[i]);     // star: first email <-> every other email
            adj[acc[i]].push_back(acc[1]);
        }
    unordered_set<string> seen;
    Accounts res;
    for (auto& [email, _] : name) {
        if (seen.count(email)) continue;
        vector<string> group, st = {email};
        seen.insert(email);
        while (!st.empty()) {
            string e = st.back();
            st.pop_back();
            group.push_back(e);
            for (auto& nb : adj[e])
                if (seen.insert(nb).second) st.push_back(nb);
        }
        sort(group.begin(), group.end());
        group.insert(group.begin(), name[email]);
        res.push_back(group);
    }
    return sortedResult(res);
}

// ---------- Approach 2: Union-Find over Accounts ⭐ ----------
struct DSU {
    vector<int> p, rank;
    DSU(int n) : p(n), rank(n, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return;
        if (rank[a] < rank[b]) swap(a, b);
        p[b] = a;
        if (rank[a] == rank[b]) rank[a]++;
    }
};

Accounts accountsMerge(const Accounts& accounts) {
    int n = accounts.size();
    DSU dsu(n);
    unordered_map<string, int> owner;          // email -> first account that had it
    for (int i = 0; i < n; i++)
        for (size_t j = 1; j < accounts[i].size(); j++) {
            auto [it, fresh] = owner.emplace(accounts[i][j], i);
            if (!fresh) dsu.unite(it->second, i);   // shared email links the two accounts
        }
    unordered_map<int, vector<string>> groups;
    for (auto& [email, acc] : owner) groups[dsu.find(acc)].push_back(email);
    Accounts res;
    for (auto& [root, emails] : groups) {
        sort(emails.begin(), emails.end());
        emails.insert(emails.begin(), accounts[root][0]);
        res.push_back(emails);
    }
    return sortedResult(res);
}

// ---------- Driver ----------
string str(const Accounts& a) {
    string s = "[";
    for (size_t i = 0; i < a.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < a[i].size(); j++) s += (j ? ",\"" : "\"") + a[i][j] + "\"";
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<Accounts> tests = {
        {{"John", "johnsmith@mail.com", "john_newyork@mail.com"}, {"John", "johnsmith@mail.com", "john00@mail.com"},
         {"Mary", "mary@mail.com"}, {"John", "johnnybravo@mail.com"}},
        {{"Gabe", "Gabe0@m.co", "Gabe3@m.co", "Gabe1@m.co"}, {"Kevin", "Kevin3@m.co", "Kevin5@m.co", "Kevin0@m.co"},
         {"Ethan", "Ethan5@m.co", "Ethan4@m.co", "Ethan0@m.co"}, {"Hanzo", "Hanzo3@m.co", "Hanzo1@m.co", "Hanzo0@m.co"},
         {"Fern", "Fern5@m.co", "Fern1@m.co", "Fern0@m.co"}},
        {{"A", "a", "b"}, {"A", "c", "d"}, {"A", "b", "c"}}};
    for (auto& t : tests) {
        cout << "dfs: " << str(accountsMergeDFS(t)) << "\n";
        cout << "dsu: " << str(accountsMerge(t)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - auto [it, fresh] = m.emplace(k, v); inserts only if absent and tells you which happened (no map[] side effect).
 * - seen.insert(x).second is true only for a new element: test-and-mark in one call.
 * - v.insert(v.begin(), x) prepends (O(n) shift, fine for short lists).
 */
