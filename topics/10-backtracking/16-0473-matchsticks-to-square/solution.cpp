/*
 * 0473. Matchsticks to Square  |  Medium  |  Backtracking
 * Link: https://leetcode.com/problems/matchsticks-to-square/
 *
 * Problem: Use every matchstick exactly once (no breaking) to form a square?
 *
 * Examples:
 *   [1,1,2,2,2]                    -> true
 *   [3,3,3,3,4]                    -> false
 *   [5,5,5,5,4,4,4,4,3,3,3,3]      -> true   (sides of 12)
 *   [1,1,1,1]                      -> true
 *   [1,2,3]                        -> false  (sum not divisible by 4)
 *
 * Approaches:
 *   1. Bitmask DP over used sticks    O(n * 2^n) time, O(2^n) space
 *   2. Bucket backtracking  ⭐        O(4^n) worst, fast with pruning; O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Bitmask DP over Used Sticks ----------
bool makesquareDP(const vector<int>& m) {
    int n = m.size();
    long long total = accumulate(m.begin(), m.end(), 0LL);
    if (n < 4 || total % 4) return false;
    long long side = total / 4;
    vector<long long> fill(1 << n, -1);       // fill of the side being built, -1 = unreachable
    fill[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (fill[mask] < 0) continue;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) continue;
            if (fill[mask] + m[i] > side) continue;          // stick would overflow this side
            fill[mask | 1 << i] = (fill[mask] + m[i]) % side; // full side wraps to 0
        }
    }
    return fill[(1 << n) - 1] == 0;
}

// ---------- Approach 2: Bucket Backtracking ⭐ ----------
bool place(const vector<int>& m, int i, array<long long, 4>& sides, long long side) {
    if (i == (int)m.size()) return true;      // all sticks placed and none overflowed => all sides equal
    for (int s = 0; s < 4; s++) {
        if (sides[s] + m[i] > side) continue;
        bool seen = false;                    // same fill as an earlier side = same subtree
        for (int t = 0; t < s; t++) seen |= sides[t] == sides[s];
        if (seen) continue;
        sides[s] += m[i];
        if (place(m, i + 1, sides, side)) return true;
        sides[s] -= m[i];
    }
    return false;
}

bool makesquare(vector<int> matchsticks) {
    long long total = accumulate(matchsticks.begin(), matchsticks.end(), 0LL);
    if (matchsticks.size() < 4 || total % 4) return false;
    long long side = total / 4;
    sort(matchsticks.rbegin(), matchsticks.rend());   // big sticks first: fail early
    if (matchsticks[0] > side) return false;
    array<long long, 4> sides{};
    return place(matchsticks, 0, sides, side);
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{1, 1, 2, 2, 2}, {3, 3, 3, 3, 4}, {5, 5, 5, 5, 4, 4, 4, 4, 3, 3, 3, 3}, {1, 1, 1, 1}, {1, 2, 3}};
    cout << boolalpha;
    for (auto& t : tests) {
        cout << "bitmaskDP: " << makesquareDP(t) << "\n";
        cout << "buckets  : " << makesquare(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - accumulate(..., 0LL) sums in long long; a plain 0 would sum in int and can overflow.
 * - sort(v.rbegin(), v.rend()) sorts descending.
 * - array<long long, 4> sides{} value-initialises all four sides to 0.
 * - mask >> i & 1 tests bit i (>> binds tighter than &).
 */
