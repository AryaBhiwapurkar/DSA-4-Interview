"""
0060. Permutation Sequence  |  Hard  |  Math & Geometry
Link: https://leetcode.com/problems/permutation-sequence/

Problem: Return the k-th (1-indexed) lexicographic permutation of 1..n as a string.

Examples:
  n=3, k=3     -> "213"
  n=4, k=9     -> "2314"
  n=3, k=1     -> "123"
  n=1, k=1     -> "1"
  n=4, k=24    -> "4321"
  n=9, k=362880 -> "987654321"

Approaches:
  1. Step forward k-1 times (next permutation)   O(k * n) time, O(n) space
  2. Factorial digits  ⭐                         O(n^2) time, O(n) space   <- go-to
"""

from itertools import islice, permutations
from math import factorial


# ---------- Approach 1: Step Forward k - 1 Times ----------
def get_permutation_step(n: int, k: int) -> str:
    # permutations() of a sorted input yields lexicographic order; skip k - 1 of them
    perm = next(islice(permutations(range(1, n + 1)), k - 1, None))
    return "".join(map(str, perm))


# ---------- Approach 2: Factorial Digits ⭐ ----------
def get_permutation(n: int, k: int) -> str:
    unused = [str(d) for d in range(1, n + 1)]
    k -= 1  # 0-based rank
    res = []
    for i in range(n, 0, -1):
        idx, k = divmod(k, factorial(i - 1))  # which block of (i-1)! permutations
        res.append(unused.pop(idx))
    return "".join(res)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(3, 3), (4, 9), (3, 1), (1, 1), (4, 24), (9, 362880)]
    for n, k in tests:
        print(f'step     : "{get_permutation_step(n, k)}"')
        print(f'factorial: "{get_permutation(n, k)}"')
        print("---")

"""
Syntax notes (Python):
- itertools.permutations of sorted input is lexicographic; islice(it, k-1, None) skips ahead.
- divmod(k, f) returns (k // f, k % f) in one call.
- list.pop(idx) removes and returns the idx-th element.
"""
