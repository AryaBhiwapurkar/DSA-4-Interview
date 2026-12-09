/*
 * 0461. Hamming Distance  |  Easy  |  Bit Manipulation
 * Link: https://leetcode.com/problems/hamming-distance/
 *
 * Problem: Number of bit positions where x and y differ.
 *
 * Examples:
 *   x = 1, y = 4              -> 2
 *   x = 3, y = 1              -> 1
 *   x = 0, y = 0              -> 0
 *   x = 0, y = 2147483647     -> 31
 *
 * Approaches:
 *   1. Compare bit by bit              O(32) time, O(1) space
 *   2. XOR + Kernighan popcount  ⭐    O(k) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Compare Bit by Bit ----------
int hammingDistanceBits(int x, int y) {
    int d = 0;
    for (int i = 0; i < 32; i++) d += ((x >> i) & 1) != ((y >> i) & 1);
    return d;
}

// ---------- Approach 2: XOR + Kernighan Popcount ⭐ ----------
int hammingDistance(int x, int y) {
    int z = x ^ y, d = 0;                      // 1 exactly where they differ
    while (z) {
        z &= z - 1;                            // drop the lowest 1
        d++;
    }
    return d;                                  // or __builtin_popcount(x ^ y)
}

// ---------- Driver ----------
int main() {
    vector<pair<int, int>> tests = {{1, 4}, {3, 1}, {0, 0}, {0, INT_MAX}};
    for (auto [x, y] : tests) {
        cout << "bits     : " << hammingDistanceBits(x, y) << "\n";
        cout << "kernighan: " << hammingDistance(x, y) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - __builtin_popcount(unsigned) counts set bits (GCC/Clang); C++20 has std::popcount.
 * - z &= z - 1 clears the lowest set bit.
 * - A bool added to an int counts as 0 or 1.
 */
