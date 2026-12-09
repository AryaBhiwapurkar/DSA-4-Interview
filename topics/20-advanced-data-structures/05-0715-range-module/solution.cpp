/*
 * 0715. Range Module  |  Hard  |  Advanced Data Structures
 * Link: https://leetcode.com/problems/range-module/
 *
 * Problem: Track half-open ranges: addRange, removeRange, queryRange (fully covered?).
 *
 * Examples:
 *   addRange(10,20), removeRange(14,16), queryRange(10,14), queryRange(13,15), queryRange(16,17)
 *     -> [null,null,null,true,false,true]
 *   addRange(10,20), removeRange(14,16), addRange(20,30), queryRange(16,25), removeRange(10,30),
 *   queryRange(10,11), addRange(5,8), addRange(8,9), queryRange(5,9), queryRange(4,6)
 *     -> [null,null,null,null,true,null,false,null,null,true,false]
 *
 * Approaches:
 *   1. List of intervals, re-merge every op   O(n log n) per op, O(n) space
 *   2. Ordered interval map  ⭐               O(log n + k) per op, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: List of Intervals, Re-merge Every Op ----------
class RangeModuleBrute {
    vector<pair<int, int>> iv;                 // disjoint, merged, sorted
public:
    void addRange(int l, int r) {
        iv.push_back({l, r});
        sort(iv.begin(), iv.end());
        vector<pair<int, int>> m;
        for (auto [a, b] : iv) {
            if (!m.empty() && a <= m.back().second) m.back().second = max(m.back().second, b);   // touching merges
            else m.push_back({a, b});
        }
        iv = m;
    }
    void removeRange(int l, int r) {
        vector<pair<int, int>> m;
        for (auto [a, b] : iv) {
            if (b <= l || a >= r) { m.push_back({a, b}); continue; }
            if (a < l) m.push_back({a, l});    // left leftover
            if (b > r) m.push_back({r, b});    // right leftover
        }
        iv = m;
    }
    bool queryRange(int l, int r) {
        for (auto [a, b] : iv)
            if (a <= l && r <= b) return true;
        return false;
    }
};

// ---------- Approach 2: Ordered Interval Map ⭐ ----------
class RangeModule {
    map<int, int> m;                           // start -> end, disjoint and merged
public:
    void addRange(int l, int r) {
        auto it = m.upper_bound(l);
        if (it != m.begin() && prev(it)->second >= l) --it;   // previous interval reaches l
        while (it != m.end() && it->first <= r) {             // absorb everything touching [l, r)
            l = min(l, it->first);
            r = max(r, it->second);
            it = m.erase(it);
        }
        m[l] = r;
    }
    void removeRange(int l, int r) {
        auto it = m.upper_bound(l);
        if (it != m.begin() && prev(it)->second > l) --it;
        vector<pair<int, int>> keep;
        while (it != m.end() && it->first < r) {
            if (it->first < l) keep.push_back({it->first, l});
            if (it->second > r) keep.push_back({r, it->second});
            it = m.erase(it);
        }
        for (auto [a, b] : keep) m[a] = b;
    }
    bool queryRange(int l, int r) {
        auto it = m.upper_bound(l);
        if (it == m.begin()) return false;     // nothing starts at or before l
        return prev(it)->second >= r;          // merged, so one interval must cover it
    }
};

// ---------- Driver ----------
using Ops = vector<tuple<string, int, int>>;

template <class T> string run(const Ops& ops) {
    T rm;
    string out = "[null";
    for (auto& [op, l, r] : ops) {
        if (op == "add") { rm.addRange(l, r); out += ",null"; }
        else if (op == "remove") { rm.removeRange(l, r); out += ",null"; }
        else out += rm.queryRange(l, r) ? ",true" : ",false";
    }
    return out + "]";
}

int main() {
    vector<Ops> tests = {
        {{"add", 10, 20}, {"remove", 14, 16}, {"query", 10, 14}, {"query", 13, 15}, {"query", 16, 17}},
        {{"add", 10, 20}, {"remove", 14, 16}, {"add", 20, 30}, {"query", 16, 25}, {"remove", 10, 30},
         {"query", 10, 11}, {"add", 5, 8}, {"add", 8, 9}, {"query", 5, 9}, {"query", 4, 6}}};
    for (auto& ops : tests) {
        cout << "brute: " << run<RangeModuleBrute>(ops) << "\n";
        cout << "map  : " << run<RangeModule>(ops) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - m.upper_bound(l) = first key > l; prev(it) is the last interval starting at or before l.
 * - it = m.erase(it) erases and advances safely inside a loop.
 * - auto [a, b] binds a pair's first/second by value.
 */
