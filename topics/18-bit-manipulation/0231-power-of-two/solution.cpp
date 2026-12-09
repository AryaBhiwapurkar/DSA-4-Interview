/*
 * 0231. Power of Two  |  Easy  |  Bit Manipulation
 * Link: https://leetcode.com/problems/power-of-two/
 *
 * Problem: Is n equal to 2^x for some x >= 0?
 *
 * Examples:
 *   1             -> true
 *   16            -> true
 *   3             -> false
 *   0             -> false
 *   -16           -> false
 *   1073741824    -> true    (2^30)
 *   -2147483648   -> false
 *
 * Approaches:
 *   1. Divide by 2 while even        O(log n) time, O(1) space
 *   2. n > 0 && n & (n-1) == 0  ⭐   O(1) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Divide by 2 While Even ----------
bool isPowerOfTwoLoop(int n) {
    if (n <= 0) return false;
    while (n % 2 == 0) n /= 2;
    return n == 1;
}

// ---------- Approach 2: n & (n - 1) ⭐ ----------
bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;        // n > 0 first: skips n - 1 overflow at INT_MIN
}

// ---------- Driver ----------
int main() {
    cout << boolalpha;
    for (int n : {1, 16, 3, 0, -16, 1073741824, INT_MIN}) {
        cout << "loop : " << isPowerOfTwoLoop(n) << "\n";
        cout << "bits : " << isPowerOfTwo(n) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Parenthesise (n & (n - 1)) == 0: == binds tighter than &.
 * - && short-circuits, so n - 1 is never computed for INT_MIN.
 * - Alternative: (n & -n) == n isolates the lowest set bit.
 */
