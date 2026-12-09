/*
 * 0216. Combination Sum III  |  Medium  |  Backtracking
 * Link: https://leetcode.com/problems/combination-sum-iii/
 *
 * Problem: All sets of k distinct digits 1..9 that sum to n.
 *
 * Examples:
 *   k=3, n=7    -> [[1,2,4]]
 *   k=3, n=9    -> [[1,2,6],[1,3,5],[2,3,4]]
 *   k=4, n=1    -> []
 *   k=9, n=45   -> [[1,2,3,4,5,6,7,8,9]]
 *   k=2, n=18   -> []
 *
 * Approaches:
 *   1. Bitmask over all 512 subsets      O(2^9 * 9) time, O(1) extra
 *   2. Backtracking with pruning  ⭐     O(C(9,k) * k) time, O(k) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Bitmask Over All 512 Subsets ----------
vector<vector<int>> combinationSum3Mask(int k, int n) {
    vector<vector<int>> res;
    for (int mask = 0; mask < (1 << 9); mask++) {
        if (__builtin_popcount(mask) != k) continue;
        vector<int> combo;
        int sum = 0;
        for (int d = 0; d < 9; d++)
            if (mask >> d & 1) { combo.push_back(d + 1); sum += d + 1; }
        if (sum == n) res.push_back(combo);
    }
    sort(res.begin(), res.end());              // same order as backtracking
    return res;
}

// ---------- Approach 2: Backtracking with Pruning ⭐ ----------
void bt(int start, int k, int remaining, vector<int>& path, vector<vector<int>>& res) {
    if ((int)path.size() == k) {
        if (remaining == 0) res.push_back(path);
        return;
    }
    for (int d = start; d <= 9; d++) {
        if (d > remaining) break;              // digits only grow from here
        path.push_back(d);
        bt(d + 1, k, remaining - d, path, res);   // d + 1: each digit at most once
        path.pop_back();
    }
}

vector<vector<int>> combinationSum3(int k, int n) {
    vector<int> path;
    vector<vector<int>> res;
    bt(1, k, n, path, res);
    return res;
}

// ---------- Driver ----------
string str(const vector<vector<int>>& r) {
    string s = "[";
    for (size_t i = 0; i < r.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < r[i].size(); j++) s += (j ? "," : "") + to_string(r[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<pair<int, int>> tests = {{3, 7}, {3, 9}, {4, 1}, {9, 45}, {2, 18}};
    for (auto [k, n] : tests) {
        cout << "mask: " << str(combinationSum3Mask(k, n)) << "\n";
        cout << "bt  : " << str(combinationSum3(k, n)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - __builtin_popcount(mask) counts set bits (GCC/Clang builtin).
 * - mask >> d & 1 tests bit d (>> binds tighter than &).
 * - break (not continue) once d > remaining: the loop is increasing.
 */
