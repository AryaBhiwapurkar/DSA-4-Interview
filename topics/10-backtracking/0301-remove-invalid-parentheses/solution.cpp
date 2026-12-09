/*
 * 0301. Remove Invalid Parentheses  |  Hard  |  Backtracking
 * Link: https://leetcode.com/problems/remove-invalid-parentheses/
 *
 * Problem: Remove the minimum number of parentheses to make s valid; return
 *          all distinct results (printed sorted).
 *
 * Examples:
 *   "()())()"    -> ["(())()","()()()"]
 *   "(a)())()"   -> ["(a())()","(a)()()"]
 *   ")("         -> [""]
 *   "x("         -> ["x"]
 *   "((()"       -> ["()"]
 *   "n"          -> ["n"]
 *
 * Approaches:
 *   1. BFS by number of removals       O(2^n * n) time, O(2^n) space
 *   2. DFS with removal budgets  ⭐    O(2^n * n) worst time, O(n) recursion   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

bool isValid(const string& s) {
    int open = 0;
    for (char c : s) {
        if (c == '(') open++;
        else if (c == ')' && --open < 0) return false;
    }
    return open == 0;
}

// ---------- Approach 1: BFS by Number of Removals ----------
vector<string> removeInvalidParenthesesBFS(const string& s) {
    set<string> level = {s};
    while (true) {
        vector<string> found;
        for (auto& t : level)
            if (isValid(t)) found.push_back(t);
        if (!found.empty()) return found;      // first level with a valid string is minimal
        set<string> next;
        for (auto& t : level)
            for (size_t i = 0; i < t.size(); i++)
                if (t[i] == '(' || t[i] == ')') next.insert(t.substr(0, i) + t.substr(i + 1));
        level = next;
    }
}

// ---------- Approach 2: DFS with Removal Budgets ⭐ ----------
void dfs(const string& s, size_t i, int l, int r, int open, string& path, set<string>& out) {
    if (i == s.size()) {
        if (l == 0 && r == 0 && open == 0) out.insert(path);
        return;
    }
    char c = s[i];
    if (c == '(') {
        if (l > 0) dfs(s, i + 1, l - 1, r, open, path, out);              // remove
        path.push_back(c);
        dfs(s, i + 1, l, r, open + 1, path, out);                         // keep
        path.pop_back();
    } else if (c == ')') {
        if (r > 0) dfs(s, i + 1, l, r - 1, open, path, out);              // remove
        if (open > 0) {                                                   // keep only if matched
            path.push_back(c);
            dfs(s, i + 1, l, r, open - 1, path, out);
            path.pop_back();
        }
    } else {
        path.push_back(c);
        dfs(s, i + 1, l, r, open, path, out);
        path.pop_back();
    }
}

vector<string> removeInvalidParentheses(const string& s) {
    int l = 0, r = 0;                          // minimum '(' and ')' to remove
    for (char c : s) {
        if (c == '(') l++;
        else if (c == ')') { if (l > 0) l--; else r++; }
    }
    set<string> out;
    string path;
    dfs(s, 0, l, r, 0, path, out);
    return vector<string>(out.begin(), out.end());
}

// ---------- Driver ----------
string str(const vector<string>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ",\"" : "\"") + v[i] + "\"";
    return s + "]";
}

int main() {
    for (string s : {"()())()", "(a)())()", ")(", "x(", "((()", "n"}) {
        cout << "bfs: " << str(removeInvalidParenthesesBFS(s)) << "\n";
        cout << "dfs: " << str(removeInvalidParentheses(s)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - set<string> both dedupes and sorts the results.
 * - t.substr(0, i) + t.substr(i + 1) deletes the character at i.
 * - else if (c == ')' && --open < 0): decrement inside the condition, evaluated only for ')'.
 */
