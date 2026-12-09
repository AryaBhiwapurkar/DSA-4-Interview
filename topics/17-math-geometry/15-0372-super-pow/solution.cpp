/*
 * 0372. Super Pow  |  Medium  |  Math & Geometry
 * Link: https://leetcode.com/problems/super-pow/
 *
 * Problem: a^b mod 1337, where b is a huge number given as a digit array.
 *
 * Examples:
 *   a = 2,          b = [3]             -> 8
 *   a = 2,          b = [1,0]           -> 1024
 *   a = 1,          b = [4,3,3,8,5,2]   -> 1
 *   a = 2147483647, b = [2,0,0]         -> 1198
 *   a = 2,          b = [1,1]           -> 711   (2048 mod 1337)
 *   a = 1337,       b = [5]             -> 0
 *
 * Approaches:
 *   1. Right-to-left digits (base^10 each step)   O(len b) time, O(1) space
 *   2. Left-to-right digits (Horner)  ⭐          O(len b) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1337;

int powmod(int x, int e) {                     // x < MOD, small e; fast power anyway
    int r = 1;
    x %= MOD;
    while (e > 0) {
        if (e & 1) r = r * x % MOD;            // 1336 * 1336 fits in int
        x = x * x % MOD;
        e >>= 1;
    }
    return r;
}

// ---------- Approach 1: Right-to-left Digits ----------
int superPowRightToLeft(int a, const vector<int>& b) {
    int res = 1, base = a % MOD;               // base = a^(10^k) for the k-th digit from the right
    for (int i = (int)b.size() - 1; i >= 0; i--) {
        res = res * powmod(base, b[i]) % MOD;
        base = powmod(base, 10);
    }
    return res;
}

// ---------- Approach 2: Left-to-right Digits (Horner) ⭐ ----------
int superPow(int a, const vector<int>& b) {
    int res = 1;
    a %= MOD;                                  // reduce first so products stay small
    for (int d : b) res = powmod(res, 10) * powmod(a, d) % MOD;   // a^(10e+d) = (a^e)^10 * a^d
    return res;
}

// ---------- Driver ----------
int main() {
    vector<pair<int, vector<int>>> tests = {{2, {3}}, {2, {1, 0}}, {1, {4, 3, 3, 8, 5, 2}},
                                            {2147483647, {2, 0, 0}}, {2, {1, 1}}, {1337, {5}}};
    for (auto& [a, b] : tests) {
        cout << "rightToLeft: " << superPowRightToLeft(a, b) << "\n";
        cout << "horner     : " << superPow(a, b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Reduce before multiplying: (MOD - 1)^2 < 2^31, so int arithmetic is safe here.
 * - e & 1 tests the lowest bit; e >>= 1 halves the exponent (fast power).
 * - for (int d : b) walks digits most significant first.
 */
