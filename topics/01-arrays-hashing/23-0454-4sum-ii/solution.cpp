/*
 * 0454. 4Sum II  |  Medium  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/4sum-ii/
 *
 * Problem: Count index tuples (i, j, k, l) with
 *          nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0.
 *
 * Examples:
 *   [1,2], [-2,-1], [-1,2], [0,2]       -> 2
 *   [0], [0], [0], [0]                  -> 1
 *   [-1,-1], [-1,1], [-1,1], [1,-1]     -> 6
 *   [0,0], [0,0], [0,0], [0,0]          -> 16
 *   [1], [1], [1], [1]                  -> 0
 *
 * Approaches:
 *   1. Brute force              O(n^4) time, O(1) space
 *   2. Pair-sum hashmap  ⭐     O(n^2) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using V = vector<int>;

// ---------- Approach 1: Brute Force ----------
int fourSumCountBrute(const V& a, const V& b, const V& c, const V& d) {
    int res = 0;
    for (int w : a)
        for (int x : b)
            for (int y : c)
                for (int z : d)
                    if (w + x + y + z == 0) res++;
    return res;
}

// ---------- Approach 2: Pair-sum Hashmap ⭐ ----------
int fourSumCount(const V& nums1, const V& nums2, const V& nums3, const V& nums4) {
    unordered_map<int, int> cnt;
    for (int a : nums1)
        for (int b : nums2) cnt[a + b]++;
    int res = 0;
    for (int c : nums3)
        for (int d : nums4) {
            auto it = cnt.find(-(c + d));        // find: don't insert zeros
            if (it != cnt.end()) res += it->second;
        }
    return res;
}

// ---------- Driver ----------
int main() {
    vector<array<V, 4>> tests = {{V{1, 2}, V{-2, -1}, V{-1, 2}, V{0, 2}},
                                 {V{0}, V{0}, V{0}, V{0}},
                                 {V{-1, -1}, V{-1, 1}, V{-1, 1}, V{1, -1}},
                                 {V{0, 0}, V{0, 0}, V{0, 0}, V{0, 0}},
                                 {V{1}, V{1}, V{1}, V{1}}};
    for (auto& t : tests) {
        cout << "brute  : " << fourSumCountBrute(t[0], t[1], t[2], t[3]) << "\n";
        cout << "hashmap: " << fourSumCount(t[0], t[1], t[2], t[3]) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - cnt[key]++ default-inserts 0 then increments: handy for counting.
 * - cnt.find(key) looks up without inserting; compare with cnt.end().
 * - array<V, 4> holds the four input arrays of one test case.
 */
