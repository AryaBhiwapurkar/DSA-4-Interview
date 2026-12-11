/*
 * 1231. Divide Chocolate  |  Hard  |  Binary Search  (Premium)
 * Link: https://leetcode.com/problems/divide-chocolate/
 *
 * Problem: Cut the row into k + 1 consecutive pieces; you get the smallest
 *          piece. Maximise its total sweetness.
 *
 * Examples:
 *   [1,2,3,4,5,6,7,8,9], k=5     -> 6
 *   [5,6,7,8,9,1,2,3,4], k=8     -> 1
 *   [1,2,2,1,2,2,1,2,2], k=2     -> 5
 *   [5], k=0                     -> 5
 *   [1,1,1], k=2                 -> 1
 *
 * Approaches:
 *   1. Try every value                O(n * S/k) time, O(1) space
 *   2. Binary search + greedy  ⭐     O(n log(S/k)) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// Greedy: cut as soon as the current piece reaches x; count completed pieces.
bool canGive(const vector<int>& a, int k, long long x) {
    long long cur = 0;
    int pieces = 0;
    for (int v : a) {
        cur += v;
        if (cur >= x) { pieces++; cur = 0; }
    }
    return pieces >= k + 1;                    // extra pieces merge without hurting the minimum
}

// ---------- Approach 1: Try Every Value ----------
int maximizeSweetnessLinear(const vector<int>& a, int k) {
    long long x = 1;
    while (canGive(a, k, x + 1)) x++;
    return x;
}

// ---------- Approach 2: Binary Search + Greedy ⭐ ----------
int maximizeSweetness(const vector<int>& sweetness, int k) {
    long long lo = 1, hi = accumulate(sweetness.begin(), sweetness.end(), 0LL) / (k + 1);
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;   // upper midpoint: we move lo = mid
        if (canGive(sweetness, k, mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 2, 3, 4, 5, 6, 7, 8, 9}, 5}, {{5, 6, 7, 8, 9, 1, 2, 3, 4}, 8},
                                            {{1, 2, 2, 1, 2, 2, 1, 2, 2}, 2}, {{5}, 0}, {{1, 1, 1}, 2}};
    for (auto& [a, k] : tests) {
        cout << "linear: " << maximizeSweetnessLinear(a, k) << "\n";
        cout << "binary: " << maximizeSweetness(a, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - accumulate(..., 0LL) sums in long long; a plain 0 would sum in int.
 * - lo + (hi - lo + 1) / 2 is the upper midpoint for "largest feasible" searches.
 * - if (cur >= x) { pieces++; cur = 0; } keeps the greedy cut in one line.
 */
