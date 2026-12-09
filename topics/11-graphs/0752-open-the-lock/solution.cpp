/*
 * 0752. Open the Lock  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/open-the-lock/
 *
 * Problem: Fewest single-wheel turns from "0000" to target, avoiding deadends; -1 if impossible.
 *
 * Examples:
 *   ["0201","0101","0102","1212","2002"], "0202"                            -> 6
 *   ["8888"], "0009"                                                        -> 1
 *   ["8887","8889","8878","8898","8788","8988","7888","9888"], "8888"       -> -1
 *   ["0000"], "8888"                                                        -> -1
 *   [], "0000"                                                              -> 0
 *
 * Approaches:
 *   1. BFS  ⭐                 O(10^4 * 8 * 4) time, O(10^4) space   <- go-to
 *   2. Bidirectional BFS       same worst case, far fewer states in practice
 */

#include <bits/stdc++.h>
using namespace std;

vector<string> neighbours(const string& s) {
    vector<string> out;
    for (int i = 0; i < 4; i++)
        for (int delta : {1, 9}) {             // +1 and -1 (as +9) with wraparound
            string t = s;
            t[i] = '0' + (t[i] - '0' + delta) % 10;
            out.push_back(t);
        }
    return out;
}

// ---------- Approach 1: BFS ⭐ ----------
int openLock(const vector<string>& deadends, const string& target) {
    unordered_set<string> seen(deadends.begin(), deadends.end());   // deadends count as visited
    if (seen.count("0000")) return -1;
    queue<string> q;
    q.push("0000");
    seen.insert("0000");
    for (int depth = 0; !q.empty(); depth++) {
        for (int sz = q.size(); sz > 0; sz--) {
            string s = q.front();
            q.pop();
            if (s == target) return depth;
            for (auto& t : neighbours(s))
                if (seen.insert(t).second) q.push(t);   // insert() returns false if present
        }
    }
    return -1;
}

// ---------- Approach 2: Bidirectional BFS ----------
int openLockBidirectional(const vector<string>& deadends, const string& target) {
    unordered_set<string> dead(deadends.begin(), deadends.end());
    if (dead.count("0000") || dead.count(target)) return -1;
    if (target == "0000") return 0;
    unordered_set<string> a = {"0000"}, b = {target}, seen = {"0000", target};
    for (int depth = 1; !a.empty() && !b.empty(); depth++) {
        if (a.size() > b.size()) swap(a, b);   // always expand the smaller frontier
        unordered_set<string> next;
        for (auto& s : a)
            for (auto& t : neighbours(s)) {
                if (b.count(t)) return depth;  // frontiers meet
                if (dead.count(t) || seen.count(t)) continue;
                seen.insert(t);
                next.insert(t);
            }
        a = move(next);
    }
    return -1;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<string>, string>> tests = {
        {{"0201", "0101", "0102", "1212", "2002"}, "0202"},
        {{"8888"}, "0009"},
        {{"8887", "8889", "8878", "8898", "8788", "8988", "7888", "9888"}, "8888"},
        {{"0000"}, "8888"},
        {{}, "0000"}};
    for (auto& [dead, target] : tests) {
        cout << "bfs : " << openLock(dead, target) << "\n";
        cout << "bi  : " << openLockBidirectional(dead, target) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - (d + 9) % 10 is d - 1 with wraparound and never negative.
 * - set.insert(x).second is true only if x was new: visit-check and mark in one call.
 * - for (int sz = q.size(); sz > 0; sz--) processes exactly one BFS level.
 * - a = move(next) swaps in the new frontier without copying.
 */
