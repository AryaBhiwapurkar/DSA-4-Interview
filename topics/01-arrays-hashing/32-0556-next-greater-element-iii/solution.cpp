/*
 * 0556. Next Greater Element III  |  Medium  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/next-greater-element-iii/
 *
 * Problem: Smallest integer > n using exactly n's digits; -1 if none or if it
 *          doesn't fit in a signed 32-bit integer.
 *
 * Examples:
 *   12          -> 21
 *   21          -> -1
 *   230241      -> 230412
 *   2147483486  -> -1      (next would be 2147483648 > INT_MAX)
 *   1999999999  -> -1      (9199999999 overflows)
 *   12443322    -> 13222344
 *   7           -> -1
 *
 * Approaches:
 *   1. Try every change point              O(d^3 log d) time, O(d) space
 *   2. Next permutation on digits  ⭐      O(d) time, O(d) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Try Every Change Point ----------
int nextGreaterElementBrute(int n) {
    string d = to_string(n);
    long long best = -1;
    for (size_t i = 0; i < d.size(); i++)
        for (size_t j = i + 1; j < d.size(); j++)
            if (d[j] > d[i]) {
                string rest = d.substr(i);
                rest.erase(rest.find(d[j]), 1);   // one copy of the bigger digit moves to position i
                sort(rest.begin(), rest.end());
                long long cand = stoll(d.substr(0, i) + d[j] + rest);
                if (best == -1 || cand < best) best = cand;
            }
    return (best == -1 || best > INT_MAX) ? -1 : (int)best;
}

// ---------- Approach 2: Next Permutation on Digits ⭐ ----------
int nextGreaterElement(int n) {
    string d = to_string(n);
    int i = (int)d.size() - 2;
    while (i >= 0 && d[i] >= d[i + 1]) i--;      // descending suffix is already maximal
    if (i < 0) return -1;
    int j = (int)d.size() - 1;
    while (d[j] <= d[i]) j--;                    // rightmost digit bigger than the pivot
    swap(d[i], d[j]);
    reverse(d.begin() + i + 1, d.end());         // smallest arrangement of the suffix
    long long res = stoll(d);                    // may exceed INT_MAX
    return res > INT_MAX ? -1 : (int)res;
}

// ---------- Driver ----------
int main() {
    vector<int> tests = {12, 21, 230241, 2147483486, 1999999999, 12443322, 7};
    for (int n : tests) {
        cout << "brute   : " << nextGreaterElementBrute(n) << "\n";
        cout << "nextperm: " << nextGreaterElement(n) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - to_string(n) / stoll(s) convert between numbers and digit strings; stoll avoids int overflow.
 * - reverse(d.begin() + i + 1, d.end()) reverses just the suffix.
 * - std::next_permutation(d.begin(), d.end()) does steps 1-3 in one call (returns false if none).
 */
