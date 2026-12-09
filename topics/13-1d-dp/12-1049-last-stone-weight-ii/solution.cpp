/*
 * 1049. Last Stone Weight II  |  Medium  |  1-D Dynamic Programming
 * Link: https://leetcode.com/problems/last-stone-weight-ii/
 *
 * Problem: Smash pairs (y - x remains); smallest possible final weight.
 *          Equivalent to splitting stones into two groups with minimum difference.
 *
 * Examples:
 *   [2,7,4,1,8,1]        -> 1
 *   [31,26,33,21,40]     -> 5
 *   [1]                  -> 1
 *   [5,5]                -> 0
 *   [1,2,4]              -> 1
 *
 * Approaches:
 *   1. Set of reachable sums         O(n * S) time, O(S) space
 *   2. Boolean knapsack array  ⭐    O(n * S) time, O(S) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Set of Reachable Sums ----------
int lastStoneWeightIISet(const vector<int>& stones) {
    int total = accumulate(stones.begin(), stones.end(), 0);
    unordered_set<int> sums = {0};
    for (int x : stones) {
        unordered_set<int> next = sums;
        for (int s : sums) next.insert(s + x);
        sums = move(next);
    }
    int best = 0;
    for (int s : sums)
        if (s <= total / 2) best = max(best, s);
    return total - 2 * best;
}

// ---------- Approach 2: Boolean Knapsack Array ⭐ ----------
int lastStoneWeightII(const vector<int>& stones) {
    int total = accumulate(stones.begin(), stones.end(), 0), half = total / 2;
    vector<bool> can(half + 1, false);
    can[0] = true;
    for (int x : stones)
        for (int s = half; s >= x; s--)          // downward: each stone used at most once
            if (can[s - x]) can[s] = true;
    for (int s = half; s >= 0; s--)
        if (can[s]) return total - 2 * s;        // closest group to total / 2
    return total;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{2, 7, 4, 1, 8, 1}, {31, 26, 33, 21, 40}, {1}, {5, 5}, {1, 2, 4}};
    for (auto& t : tests) {
        cout << "set     : " << lastStoneWeightIISet(t) << "\n";
        cout << "knapsack: " << lastStoneWeightII(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - accumulate(v.begin(), v.end(), 0) sums an int vector (use 0LL for long long).
 * - unordered_set<int> next = sums; copies the set so inserts don't affect the loop.
 * - Iterating s from high to low makes the 1-D array a 0/1 (not unbounded) knapsack.
 */
