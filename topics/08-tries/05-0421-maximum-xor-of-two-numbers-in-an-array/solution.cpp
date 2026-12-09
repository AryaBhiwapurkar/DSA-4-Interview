/*
 * 0421. Maximum XOR of Two Numbers in an Array  |  Medium  |  Tries
 * Link: https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/
 *
 * Problem: Max of nums[i] XOR nums[j] over all pairs (values in [0, 2^31 - 1]).
 *
 * Examples:
 *   [3,10,5,25,2,8]                             -> 28
 *   [14,70,53,83,49,91,36,80,92,51,66,70]       -> 127
 *   [0]                                         -> 0
 *   [8,1]                                       -> 9
 *   [2147483647,0]                              -> 2147483647
 *
 * Approaches:
 *   1. All pairs                    O(n^2) time, O(1) space
 *   2. Binary trie  ⭐              O(31 n) time, O(31 n) space   <- go-to
 *   3. Prefix set, bit by bit       O(31 n) time, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: All Pairs ----------
int findMaximumXORBrute(const vector<int>& nums) {
    int best = 0;
    for (size_t i = 0; i < nums.size(); i++)
        for (size_t j = i + 1; j < nums.size(); j++) best = max(best, nums[i] ^ nums[j]);
    return best;
}

// ---------- Approach 2: Binary Trie ⭐ ----------
int findMaximumXOR(const vector<int>& nums) {
    vector<array<int, 2>> trie(1, {0, 0});     // flat trie: node 0 = root, 0 = no child
    for (int x : nums) {
        int n = 0;
        for (int b = 30; b >= 0; b--) {        // 31 bits, most significant first
            int bit = (x >> b) & 1;
            if (!trie[n][bit]) {
                trie[n][bit] = trie.size();
                trie.push_back({0, 0});
            }
            n = trie[n][bit];
        }
    }
    int best = 0;
    for (int x : nums) {
        int n = 0, cur = 0;
        for (int b = 30; b >= 0; b--) {
            int want = ((x >> b) & 1) ^ 1;     // opposite bit makes this XOR bit 1
            if (trie[n][want]) {
                cur |= 1 << b;
                n = trie[n][want];
            } else {
                n = trie[n][want ^ 1];
            }
        }
        best = max(best, cur);
    }
    return best;
}

// ---------- Approach 3: Prefix Set, Bit by Bit ----------
int findMaximumXORPrefix(const vector<int>& nums) {
    int best = 0, mask = 0;
    for (int b = 30; b >= 0; b--) {
        mask |= 1 << b;
        unordered_set<int> prefixes;
        for (int x : nums) prefixes.insert(x & mask);
        int cand = best | (1 << b);
        for (int p : prefixes)
            if (prefixes.count(p ^ cand)) {    // p ^ q == cand  <=>  q == p ^ cand
                best = cand;
                break;
            }
    }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{3, 10, 5, 25, 2, 8}, {14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70}, {0}, {8, 1},
                                 {2147483647, 0}};
    for (auto& v : tests) {
        cout << "brute : " << findMaximumXORBrute(v) << "\n";
        cout << "trie  : " << findMaximumXOR(v) << "\n";
        cout << "prefix: " << findMaximumXORPrefix(v) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<array<int, 2>> is a flat trie: child index per bit, 0 = missing (root is never a child).
 * - (x >> b) & 1 reads bit b; cur |= 1 << b sets it.
 * - Loop from bit 30: 1 << 31 overflows a signed int (undefined behaviour).
 * - << binds tighter than & ^ |, so (1 << b) parentheses are for readability; with + they'd be required.
 */
