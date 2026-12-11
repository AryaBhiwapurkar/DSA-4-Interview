/*
 * 0731. My Calendar II  |  Medium  |  Intervals
 * Link: https://leetcode.com/problems/my-calendar-ii/
 *
 * Problem: book(start, end) adds [start, end) unless some moment would then be
 *          covered by three events; returns whether it was added.
 *
 * Examples:
 *   book(10,20), (50,60), (10,40), (5,15), (5,10), (25,55)   -> true true true false true true
 *   book(10,20), (10,20), (10,20)                             -> true true false
 *   book(1,5), (5,10), (1,10), (3,7)                          -> true true true false
 *
 * Approaches:
 *   1. Difference-map sweep             O(n) per book, O(n) space
 *   2. Bookings + overlaps lists  ⭐     O(n) per book, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Difference-Map Sweep ----------
class MyCalendarTwoSweep {
    map<int, int> delta;                       // time -> change in active count
public:
    bool book(int start, int end) {
        delta[start]++, delta[end]--;
        int active = 0;
        for (auto& [t, d] : delta) {
            active += d;
            if (active >= 3) {                 // triple booking: undo and reject
                if (--delta[start] == 0) delta.erase(start);
                if (++delta[end] == 0) delta.erase(end);
                return false;
            }
        }
        return true;
    }
};

// ---------- Approach 2: Bookings + Overlaps Lists ⭐ ----------
class MyCalendarTwo {
    vector<pair<int, int>> booked, overlaps;   // overlaps = double-booked regions
public:
    bool book(int start, int end) {
        for (auto [a, b] : overlaps)
            if (start < b && a < end) return false;   // would be a third layer
        for (auto [a, b] : booked)
            if (start < b && a < end) overlaps.push_back({max(start, a), min(end, b)});
        booked.push_back({start, end});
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
    vector<vector<pair<int, int>>> tests = {{{10, 20}, {50, 60}, {10, 40}, {5, 15}, {5, 10}, {25, 55}},
                                            {{10, 20}, {10, 20}, {10, 20}},
                                            {{1, 5}, {5, 10}, {1, 10}, {3, 7}}};
    for (auto& ops : tests) {
        run<MyCalendarTwoSweep>("sweep", ops);
        run<MyCalendarTwo>("lists", ops);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - delta[start]++, delta[end]-- uses map::operator[] to create keys with value 0 first.
 * - Erase keys whose delta returns to 0 so the map doesn't grow with dead entries.
 * - Range-for over map<int,int> visits keys in sorted order (the sweep).
 */
