/*
 * 0633. Sum of Square Numbers  |  Medium  |  Two Pointers
 * Link: https://leetcode.com/problems/sum-of-square-numbers/
 *
 * Problem: Do integers a, b exist with a^2 + b^2 = c (c >= 0)?
 *
 * Examples:
 *   c = 5            -> true   (1 + 4)
 *   c = 3            -> false
 *   c = 0            -> true   (0 + 0)
 *   c = 2            -> true   (1 + 1)
 *   c = 2147483647   -> false  (overflow test)
 *   c = 2147483600   -> true
 *
 * Approaches:
 *   1. Fix a, check the rest is a square   O(sqrt c) time, O(1) space
 *   2. Two pointers  ⭐                    O(sqrt c) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

long long isqrtLL(long long x) {               // exact floor(sqrt(x))
    long long r = (long long)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

// ---------- Approach 1: Fix a, Check the Rest Is a Square ----------
bool judgeSquareSumCheck(int c) {
    for (long long a = 0; a * a <= c; a++) {
        long long r = c - a * a, s = isqrtLL(r);
        if (s * s == r) return true;
    }
    return false;
}

// ---------- Approach 2: Two Pointers ⭐ ----------
bool judgeSquareSum(int c) {
    long long a = 0, b = isqrtLL(c);
    while (a <= b) {                           // a == b allowed (c = 2)
        long long s = a * a + b * b;           // long long: avoids overflow near INT_MAX
        if (s == c) return true;
        if (s < c) a++;
        else b--;
    }
    return false;
}

// ---------- Driver ----------
int main() {
    vector<int> tests = {5, 3, 0, 2, 2147483647, 2147483600};
    cout << boolalpha;
    for (int c : tests) {
        cout << "check  : " << judgeSquareSumCheck(c) << "\n";
        cout << "twoPtrs: " << judgeSquareSum(c) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Cast to long long before squaring: a * a + b * b overflows int near 2^31.
 * - (long long)sqrt(x) can be off by one; nudge it with two while loops.
 * - cout << boolalpha prints true/false instead of 1/0.
 */
