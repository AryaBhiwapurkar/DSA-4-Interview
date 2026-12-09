/*
 * 0732. My Calendar III  |  Hard  |  Advanced Data Structures
 * Link: https://leetcode.com/problems/my-calendar-iii/
 *
 * Problem: book(start, end) adds [start, end); return the max overlap depth so far.
 *
 * Examples:
 *   book(10,20), book(50,60), book(10,40), book(5,15), book(5,10), book(25,55)
 *     -> [null,1,1,2,3,3,3]
 *   book(1,2), book(2,3), book(1,3), book(0,1000000000)
 *     -> [null,1,1,2,3]
 *
 * Approaches:
 *   1. Difference map sweep  ⭐                 O(n) per book, O(n) space   <- go-to
 *   2. Dynamic segment tree (lazy add, max)     O(log C) per book, O(n log C) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Difference Map Sweep ⭐ ----------
class MyCalendarThree {
    map<int, int> diff;                        // time -> delta, kept in order
public:
    int book(int start, int end) {
        diff[start]++;
        diff[end]--;                           // half-open: the booking stops covering at end
        int cur = 0, best = 0;
        for (auto& [t, d] : diff) best = max(best, cur += d);
        return best;
    }
};

// ---------- Approach 2: Dynamic Segment Tree ----------
class MyCalendarThreeSegTree {
    unordered_map<long long, int> mx, lz;      // node id -> value; children 2i, 2i+1 (operator[] creates 0s)
    void add(long long node, int lo, int hi, int a, int b) {   // +1 on [a, b]
        if (b < lo || hi < a) return;
        if (a <= lo && hi <= b) { mx[node]++; lz[node]++; return; }
        int mid = lo + (hi - lo) / 2;
        add(2 * node, lo, mid, a, b);
        add(2 * node + 1, mid + 1, hi, a, b);
        mx[node] = lz[node] + max(mx[2 * node], mx[2 * node + 1]);   // no push-down needed
    }
public:
    int book(int start, int end) {
        add(1, 0, 1000000000, start, end - 1);
        return mx[1];
    }
};

// ---------- Driver ----------
template <class T> string run(const vector<pair<int, int>>& books) {
    T cal;
    string out = "[null";
    for (auto [s, e] : books) out += "," + to_string(cal.book(s, e));
    return out + "]";
}

int main() {
    vector<vector<pair<int, int>>> tests = {{{10, 20}, {50, 60}, {10, 40}, {5, 15}, {5, 10}, {25, 55}},
                                            {{1, 2}, {2, 3}, {1, 3}, {0, 1000000000}}};
    for (auto& b : tests) {
        cout << "sweep  : " << run<MyCalendarThree>(b) << "\n";
        cout << "segtree: " << run<MyCalendarThreeSegTree>(b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - map iterates keys in sorted order, which is what the sweep needs.
 * - best = max(best, cur += d) updates the running sum and the max in one expression.
 * - unordered_map<long long,int>::operator[] default-inserts 0, here on purpose (missing node = 0).
 */
