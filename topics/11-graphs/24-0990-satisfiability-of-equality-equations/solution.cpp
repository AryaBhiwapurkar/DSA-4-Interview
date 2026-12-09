/*
 * 0990. Satisfiability of Equality Equations  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/satisfiability-of-equality-equations/
 *
 * Problem: Can integers be assigned to letters so that every "x==y" / "x!=y" holds?
 *
 * Examples:
 *   ["a==b","b!=a"]                 -> false
 *   ["b==a","a==b"]                 -> true
 *   ["a==b","b==c","a==c"]          -> true
 *   ["a==b","b!=c","c==a"]          -> false
 *   ["c==c","b==d","x!=z"]          -> true
 *   ["a!=a"]                        -> false
 *
 * Approaches:
 *   1. Graph + DFS components   O(n + 26) time, O(n) space
 *   2. Union-Find  ⭐           O(n * alpha(26)) time, O(26) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Graph + DFS Components ----------
bool equationsPossibleDFS(const vector<string>& eqs) {
    vector<vector<int>> adj(26);
    for (auto& e : eqs)
        if (e[1] == '=') { adj[e[0] - 'a'].push_back(e[3] - 'a'); adj[e[3] - 'a'].push_back(e[0] - 'a'); }
    vector<int> comp(26, -1);
    for (int s = 0; s < 26; s++) {
        if (comp[s] != -1) continue;
        vector<int> st = {s};
        comp[s] = s;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : adj[u])
                if (comp[v] == -1) { comp[v] = s; st.push_back(v); }
        }
    }
    for (auto& e : eqs)
        if (e[1] == '!' && comp[e[0] - 'a'] == comp[e[3] - 'a']) return false;
    return true;
}

// ---------- Approach 2: Union-Find ⭐ ----------
bool equationsPossible(const vector<string>& equations) {
    int p[26];
    iota(p, p + 26, 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    for (auto& e : equations)                  // pass 1: all equalities first
        if (e[1] == '=') p[find(e[0] - 'a')] = find(e[3] - 'a');
    for (auto& e : equations)                  // pass 2: inequalities must cross groups
        if (e[1] == '!' && find(e[0] - 'a') == find(e[3] - 'a')) return false;
    return true;
}

// ---------- Driver ----------
int main() {
    vector<vector<string>> tests = {{"a==b", "b!=a"}, {"b==a", "a==b"}, {"a==b", "b==c", "a==c"},
                                    {"a==b", "b!=c", "c==a"}, {"c==c", "b==d", "x!=z"}, {"a!=a"}};
    cout << boolalpha;
    for (auto& t : tests) {
        cout << "dfs: " << equationsPossibleDFS(t) << "\n";
        cout << "dsu: " << equationsPossible(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - iota(p, p + 26, 0) works on plain arrays too.
 * - e[1] distinguishes "==" from "!="; e[0] and e[3] are the variables.
 * - p[find(a)] = find(b) links roots (not the raw nodes).
 */
