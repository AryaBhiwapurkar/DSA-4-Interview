/*
 * 0060. Permutation Sequence  |  Hard  |  Math & Geometry
 * Link: https://leetcode.com/problems/permutation-sequence/
 *
 * Problem: Return the k-th (1-indexed) lexicographic permutation of 1..n as a string.
 *
 * Examples:
 *   n=3, k=3     -> "213"
 *   n=4, k=9     -> "2314"
 *   n=3, k=1     -> "123"
 *   n=1, k=1     -> "1"
 *   n=4, k=24    -> "4321"
 *   n=9, k=362880 -> "987654321"
 *
 * Approaches:
 *   1. Step forward k-1 times (next permutation)   O(k * n) time, O(n) space
 *   2. Factorial digits  ⭐                         O(n^2) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Step Forward k - 1 Times ----------
string getPermutationStep(int n, int k) {
    string s;
    for (int d = 1; d <= n; d++) s += char('0' + d);
    for (int i = 1; i < k; i++) next_permutation(s.begin(), s.end());
    return s;
}

// ---------- Approach 2: Factorial Digits ⭐ ----------
string getPermutation(int n, int k) {
    vector<int> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
    vector<char> unused;
    for (int d = 1; d <= n; d++) unused.push_back(char('0' + d));
    k--;                                       // 0-based rank
    string res;
    for (int i = n; i >= 1; i--) {
        int idx = k / fact[i - 1];             // which block of (i-1)! permutations
        res += unused[idx];
        unused.erase(unused.begin() + idx);
        k %= fact[i - 1];
    }
    return res;
}

// ---------- Driver ----------
int main() {
    vector<pair<int, int>> tests = {{3, 3}, {4, 9}, {3, 1}, {1, 1}, {4, 24}, {9, 362880}};
    for (auto [n, k] : tests) {
        cout << "step     : \"" << getPermutationStep(n, k) << "\"\n";
        cout << "factorial: \"" << getPermutation(n, k) << "\"\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - std::next_permutation rearranges a range into the next lexicographic order in place.
 * - char('0' + d) turns a digit 1..9 into its character.
 * - vector::erase(begin() + idx) removes the idx-th element (O(n) shift).
 */
