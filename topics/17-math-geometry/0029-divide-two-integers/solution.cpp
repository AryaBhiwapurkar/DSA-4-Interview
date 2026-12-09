/*
 * 0029. Divide Two Integers  |  Medium  |  Math & Geometry
 * Link: https://leetcode.com/problems/divide-two-integers/
 *
 * Problem: Integer division (truncate toward zero) without *, /, %; clamp to 32-bit.
 *
 * Examples:
 *   10 / 3                  -> 3
 *   7 / -3                  -> -2
 *   -2147483648 / -1        -> 2147483647   (clamped)
 *   -2147483648 / 1         -> -2147483648
 *   1 / 1                   -> 1
 *   -7 / 2                  -> -3
 *
 * Approaches:
 *   1. Doubling (exponential search) subtraction   O(log^2 n) time, O(1) space
 *   2. Bit-shift long division  ⭐                 O(32) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Doubling Subtraction ----------
int divideDoubling(int dividend, int divisor) {
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;   // only overflow case
    bool neg = (dividend < 0) != (divisor < 0);
    long long a = llabs((long long)dividend), b = llabs((long long)divisor), q = 0;
    while (a >= b) {
        long long t = b, m = 1;
        while ((t << 1) <= a) { t <<= 1; m <<= 1; }   // biggest b * 2^k that fits
        a -= t;
        q += m;
    }
    return neg ? -q : q;
}

// ---------- Approach 2: Bit-shift Long Division ⭐ ----------
int divide(int dividend, int divisor) {
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;   // only overflow case
    bool neg = (dividend < 0) != (divisor < 0);
    long long a = llabs((long long)dividend), b = llabs((long long)divisor), q = 0;
    for (int i = 31; i >= 0; i--)
        if ((a >> i) >= b) {                    // compare shifted a, avoids overflowing b << i
            a -= b << i;
            q += 1LL << i;
        }
    return neg ? -q : q;
}

// ---------- Driver ----------
int main() {
    vector<pair<int, int>> tests = {{10, 3}, {7, -3}, {INT_MIN, -1}, {INT_MIN, 1}, {1, 1}, {-7, 2}};
    for (auto [x, y] : tests) {
        cout << "doubling: " << divideDoubling(x, y) << "\n";
        cout << "shifts  : " << divide(x, y) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - llabs((long long)x) avoids the UB of abs(INT_MIN) in 32-bit int.
 * - (a < 0) != (b < 0) is XOR of signs: true when exactly one is negative.
 * - 1LL << i keeps the shift in 64-bit; 1 << 31 overflows int.
 */
