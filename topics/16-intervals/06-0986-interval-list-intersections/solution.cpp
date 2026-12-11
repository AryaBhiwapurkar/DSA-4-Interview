/*
 * 0986. Interval List Intersections  |  Medium  |  Intervals
 * Link: https://leetcode.com/problems/interval-list-intersections/
 *
 * Problem: Intersection of two sorted, disjoint lists of closed intervals.
 *
 * Examples:
 *   [[0,2],[5,10],[13,23],[24,25]], [[1,5],[8,12],[15,24],[25,26]]
 *                                   -> [[1,2],[5,5],[8,10],[15,23],[24,24],[25,25]]
 *   [[1,3],[5,9]], []               -> []
 *   [[1,7]], [[3,10]]               -> [[3,7]]
 *   [[1,10]], [[2,3],[5,6],[9,12]]  -> [[2,3],[5,6],[9,10]]
 *
 * Approaches:
 *   1. Compare every pair     O(m * n) time, O(1) extra space
 *   2. Two pointers  ⭐       O(m + n) time, O(1) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Intervals = vector<vector<int>>;

// ---------- Approach 1: Compare Every Pair ----------
Intervals intervalIntersectionBrute(const Intervals& A, const Intervals& B) {
    Intervals res;
    for (auto& a : A)
        for (auto& b : B) {
            int lo = max(a[0], b[0]), hi = min(a[1], b[1]);
            if (lo <= hi) res.push_back({lo, hi});
        }
    return res;
}

// ---------- Approach 2: Two Pointers ⭐ ----------
Intervals intervalIntersection(const Intervals& firstList, const Intervals& secondList) {
    Intervals res;
    size_t i = 0, j = 0;
    while (i < firstList.size() && j < secondList.size()) {
        int lo = max(firstList[i][0], secondList[j][0]);
        int hi = min(firstList[i][1], secondList[j][1]);
        if (lo <= hi) res.push_back({lo, hi}); // closed: a single point counts
        if (firstList[i][1] < secondList[j][1]) i++;   // the one ending first is done
        else j++;
    }
    return res;
}

// ---------- Driver ----------
string str(const Intervals& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ",[" : "[") + to_string(v[i][0]) + "," + to_string(v[i][1]) + "]";
    return s + "]";
}

int main() {
    vector<pair<Intervals, Intervals>> tests = {{{{0, 2}, {5, 10}, {13, 23}, {24, 25}}, {{1, 5}, {8, 12}, {15, 24}, {25, 26}}},
                                                {{{1, 3}, {5, 9}}, {}},
                                                {{{1, 7}}, {{3, 10}}},
                                                {{{1, 10}}, {{2, 3}, {5, 6}, {9, 12}}}};
    for (auto& [a, b] : tests) {
        cout << "brute   : " << str(intervalIntersectionBrute(a, b)) << "\n";
        cout << "pointers: " << str(intervalIntersection(a, b)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - res.push_back({lo, hi}) builds the inner vector<int> from a brace list.
 * - size_t indices avoid signed/unsigned comparison warnings with .size().
 * - using Intervals = vector<vector<int>>; shortens repeated signatures.
 */
