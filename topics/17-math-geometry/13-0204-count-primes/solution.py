"""
0204. Count Primes  |  Medium  |  Math & Geometry
Link: https://leetcode.com/problems/count-primes/

Problem: Count the primes strictly less than n.

Examples:
  n = 10    -> 4
  n = 0     -> 0
  n = 1     -> 0
  n = 2     -> 0
  n = 3     -> 1
  n = 100   -> 25

Approaches:
  1. Trial division up to sqrt(x)   O(n sqrt n) time, O(1) space
  2. Sieve of Eratosthenes  ⭐      O(n log log n) time, O(n) space   <- go-to
"""

from math import isqrt


# ---------- Approach 1: Trial Division ----------
def count_primes_trial(n: int) -> int:
    return sum(all(x % d for d in range(2, isqrt(x) + 1)) for x in range(2, n))


# ---------- Approach 2: Sieve of Eratosthenes ⭐ ----------
def count_primes(n: int) -> int:
    if n < 3:  # no primes below 2
        return 0
    is_prime = bytearray([1]) * n
    is_prime[0] = is_prime[1] = 0
    for p in range(2, isqrt(n - 1) + 1):
        if is_prime[p]:
            is_prime[p * p :: p] = bytes(len(range(p * p, n, p)))  # smaller multiples already crossed
    return sum(is_prime)


# ---------- Driver ----------
if __name__ == "__main__":
    for n in (10, 0, 1, 2, 3, 100):
        print("trial:", count_primes_trial(n))
        print("sieve:", count_primes(n))
        print("---")

"""
Syntax notes (Python):
- math.isqrt(x) is the exact integer square root (no float rounding).
- bytearray([1]) * n is a compact 0/1 array; slice-assign bytes(k) zeros k slots at once.
- sum(generator of bools) counts the True values.
"""
