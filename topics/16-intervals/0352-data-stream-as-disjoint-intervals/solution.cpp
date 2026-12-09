/*
 * 0352. Data Stream as Disjoint Intervals  |  Hard  |  Intervals
 * Link: https://leetcode.com/problems/data-stream-as-disjoint-intervals/
 *
 * Problem: addNum(v) / getIntervals(): summarise the numbers seen so far as
 *          sorted disjoint intervals of consecutive integers.
 *
 * Examples:
 *   add 1, get, add 3, get, add 7, get, add 2, get, add 6, get
 *     -> [[1,1]] [[1,1],[3,3]] [[1,1],[3,3],[7,7]] [[1,3],[7,7]] [[1,3],[6,7]]
 *   add 5, add 5, get, add 4, add 6, get, add 0, add 2, get, add 1, get, add 3, get
 *     -> [[5,5]] [[4,6]] [[0,0],[2,2],[4,6]] [[0,2],[4,6]] [[0,6]]
 *
 * Approaches:
 *   1. Sorted set of values, build on get        O(log n) add, O(n) get, O(n) space
 *   2. Sorted map with neighbour merge  ⭐       O(log k) add, O(k) get, O(k) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Sorted Set of Values, Build on Get ----------
class SummaryRangesSet {
    set<int> vals;
public:
    void addNum(int v) { vals.insert(v); }
    vector<vector<int>> getIntervals() {
        vector<vector<int>> res;
        for (int v : vals) {
            if (!res.empty() && res.back()[1] == v - 1) res.back()[1] = v;   // extends the current run
            else res.push_back({v, v});
        }
        return res;
    }
};

// ---------- Approach 2: Sorted Map with Neighbour Merge ⭐ ----------
class SummaryRanges {
    map<int, int> iv;                          // start -> end, disjoint and non-adjacent
public:
    void addNum(int v) {
        auto right = iv.upper_bound(v);        // first interval starting after v
        int s = v, e = v;
        if (right != iv.begin()) {
            auto left = prev(right);
            if (left->second >= v) return;     // already covered
            if (left->second == v - 1) s = left->first;   // glue onto the left interval
        }
        if (right != iv.end() && right->first == v + 1) {
            e = right->second;                 // glue onto the right interval
            iv.erase(right);
        }
        iv[s] = e;
    }
    vector<vector<int>> getIntervals() {
        vector<vector<int>> res;
        for (auto [s, e] : iv) res.push_back({s, e});
        return res;
    }
};

// ---------- Driver ----------
string str(const vector<vector<int>>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ",[" : "[") + to_string(v[i][0]) + "," + to_string(v[i][1]) + "]";
    return s + "]";
}

template <class SR> void run(const string& label, const vector<int>& ops) {   // -1 = getIntervals
    SR sr;
    cout << label << ":";
    for (int op : ops) {
        if (op == -1) cout << " " << str(sr.getIntervals());
        else sr.addNum(op);
    }
    cout << "\n";
}

int main() {
    vector<vector<int>> tests = {{1, -1, 3, -1, 7, -1, 2, -1, 6, -1},
                                 {5, 5, -1, 4, 6, -1, 0, 2, -1, 1, -1, 3, -1}};
    for (auto& ops : tests) {
        run<SummaryRangesSet>("set", ops);
        run<SummaryRanges>("map", ops);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - upper_bound(v) = first key > v; prev() of it is the greatest key <= v.
 * - erase(iterator) before iv[s] = e, because `right` is invalid after erasing.
 * - res.back()[1] = v edits the last interval in place.
 */
