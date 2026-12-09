/*
 * 0260. Single Number III  |  Medium  |  Bit Manipulation
 * Link: https://leetcode.com/problems/single-number-iii/
 *
 * Problem: All values appear twice except two; return those two (printed sorted).
 *
 * Examples:
 *   [1,2,1,3,2,5]              -> [3,5]
 *   [-1,0]                     -> [-1,0]
 *   [0,1]                      -> [0,1]   (LeetCode shows [1,0]; any order)
 *   [0,-2147483648,3,3]        -> [-2147483648,0]
 *
 * Approaches:
 *   1. Hash map counts                         O(n) time, O(n) space
 *   2. XOR + split by lowest set bit  ⭐       O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> sorted2(int a, int b) { return a < b ? vector<int>{a, b} : vector<int>{b, a}; }

// ---------- Approach 1: Hash Map Counts ----------
vector<int> singleNumberMap(const vector<int>& nums) {
    unordered_map<int, int> cnt;
    for (int x : nums) cnt[x]++;
    vector<int> res;
    for (auto& [v, c] : cnt)
        if (c == 1) res.push_back(v);
    return sorted2(res[0], res[1]);
}

// ---------- Approach 2: XOR + Split by Lowest Set Bit ⭐ ----------
vector<int> singleNumber(const vector<int>& nums) {
    unsigned x = 0;
    for (int v : nums) x ^= (unsigned)v;       // pairs cancel: x = a ^ b
    unsigned d = x & -x;                       // lowest differing bit; unsigned avoids INT_MIN overflow
    int a = 0, b = 0;
    for (int v : nums) {
        if ((unsigned)v & d) a ^= v;           // a and b fall in different groups
        else b ^= v;
    }
    return sorted2(a, b);
}

// ---------- Driver ----------
string str(const vector<int>& v) { return "[" + to_string(v[0]) + "," + to_string(v[1]) + "]"; }

int main() {
    vector<vector<int>> tests = {{1, 2, 1, 3, 2, 5}, {-1, 0}, {0, 1}, {0, INT_MIN, 3, 3}};
    for (auto& t : tests) {
        cout << "map: " << str(singleNumberMap(t)) << "\n";
        cout << "xor: " << str(singleNumber(t)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - x & -x isolates the lowest set bit; do it on unsigned (unary minus wraps, no UB).
 * - (unsigned)v reinterprets the bits of a negative int as two's complement.
 * - for (auto& [v, c] : cnt) unpacks map entries.
 */
