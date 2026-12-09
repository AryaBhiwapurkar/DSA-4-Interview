/*
 * 0729. My Calendar I  |  Medium  |  Intervals
 * Link: https://leetcode.com/problems/my-calendar-i/
 *
 * Problem: book(start, end) adds [start, end) unless it overlaps an existing
 *          booking; returns whether it was added.
 *
 * Examples:
 *   book(10,20), book(15,25), book(20,30)                      -> true false true
 *   book(10,20), book(40,50), book(25,40), book(5,11), book(30,45)
 *                                                              -> true true true false false
 *
 * Approaches:
 *   1. List scan                             O(n) per book, O(n) space
 *   2. Sorted map + neighbour check  ⭐      O(log n) per book, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: List Scan ----------
class MyCalendarScan {
    vector<pair<int, int>> booked;
public:
    bool book(int start, int end) {
        for (auto [s, e] : booked)
            if (start < e && s < end) return false;   // half-open overlap test
        booked.push_back({start, end});
        return true;
    }
};

// ---------- Approach 2: Sorted Map + Neighbour Check ⭐ ----------
class MyCalendar {
    map<int, int> cal;                         // start -> end, disjoint
public:
    bool book(int start, int end) {
        auto next = cal.lower_bound(start);    // first booking starting at or after start
        if (next != cal.end() && next->first < end) return false;
        if (next != cal.begin() && prev(next)->second > start) return false;   // previous must end by start
        cal[start] = end;
        return true;
    }
};

// ---------- Driver ----------
template <class Cal> void run(const string& label, const vector<pair<int, int>>& ops) {
    Cal c;
    cout << label << ":";
    for (auto [s, e] : ops) cout << " " << (c.book(s, e) ? "true" : "false");
    cout << "\n";
}

int main() {
    vector<vector<pair<int, int>>> tests = {{{10, 20}, {15, 25}, {20, 30}},
                                            {{10, 20}, {40, 50}, {25, 40}, {5, 11}, {30, 45}}};
    for (auto& ops : tests) {
        run<MyCalendarScan>("scan", ops);
        run<MyCalendar>("map ", ops);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - map::lower_bound(k) returns the first key >= k (end() if none).
 * - prev(it) steps an iterator back; only valid when it != begin().
 * - A class template parameter lets one driver run both implementations.
 */
