/*
 * 0204. Count Primes  |  Medium  |  Math & Geometry
 * Link: https://leetcode.com/problems/count-primes/
 *
 * Problem: Count the primes strictly less than n.
 *
 * Examples:
 *   n = 10    -> 4
 *   n = 0     -> 0
 *   n = 1     -> 0
 *   n = 2     -> 0
 *   n = 3     -> 1
 *   n = 100   -> 25
 *
 * Approaches:
 *   1. Trial division up to sqrt(x)   O(n sqrt n) time, O(1) space
 *   2. Sieve of Eratosthenes  ⭐      O(n log log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Trial Division ----------
int countPrimesTrial(int n) {
    int cnt = 0;
    for (int x = 2; x < n; x++) {
        bool prime = true;
        for (int d = 2; d <= x / d; d++)        // d <= x / d avoids d * d overflow
            if (x % d == 0) { prime = false; break; }
        cnt += prime;
    }
    return cnt;
}

// ---------- Approach 2: Sieve of Eratosthenes ⭐ ----------
int countPrimes(int n) {
    if (n < 3) return 0;                       // no primes below 2
    vector<bool> isPrime(n, true);
    isPrime[0] = isPrime[1] = false;
    for (long long p = 2; p * p < n; p++)
        if (isPrime[p])
            for (long long m = p * p; m < n; m += p) isPrime[m] = false;   // smaller multiples already crossed
    return count(isPrime.begin(), isPrime.end(), true);
}

// ---------- Driver ----------
int main() {
    for (int n : {10, 0, 1, 2, 3, 100}) {
        cout << "trial: " << countPrimesTrial(n) << "\n";
        cout << "sieve: " << countPrimes(n) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<bool> is bit-packed; count(begin, end, true) still works on it.
 * - isPrime[0] = isPrime[1] = false chains the assignment.
 * - long long p keeps p * p from overflowing near n = 5e6 (and far beyond).
 */
