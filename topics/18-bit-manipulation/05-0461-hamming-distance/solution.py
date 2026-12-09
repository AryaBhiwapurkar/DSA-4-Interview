"""
0461. Hamming Distance  |  Easy  |  Bit Manipulation
Link: https://leetcode.com/problems/hamming-distance/

Problem: Number of bit positions where x and y differ.

Examples:
  x = 1, y = 4              -> 2
  x = 3, y = 1              -> 1
  x = 0, y = 0              -> 0
  x = 0, y = 2147483647     -> 31

Approaches:
  1. Compare bit by bit              O(32) time, O(1) space
  2. XOR + Kernighan popcount  ⭐    O(k) time, O(1) space   <- go-to
"""


# ---------- Approach 1: Compare Bit by Bit ----------
def hamming_distance_bits(x: int, y: int) -> int:
    return sum(((x >> i) & 1) != ((y >> i) & 1) for i in range(32))


# ---------- Approach 2: XOR + Kernighan Popcount ⭐ ----------
def hamming_distance(x: int, y: int) -> int:
    z, d = x ^ y, 0  # 1 exactly where they differ
    while z:
        z &= z - 1  # drop the lowest 1
        d += 1
    return d  # or (x ^ y).bit_count()


# ---------- Driver ----------
if __name__ == "__main__":
    for x, y in [(1, 4), (3, 1), (0, 0), (0, 2**31 - 1)]:
        print("bits     :", hamming_distance_bits(x, y))
        print("kernighan:", hamming_distance(x, y))
        print("---")

"""
Syntax notes (Python):
- int.bit_count() (3.10+) is the built-in popcount; bin(z).count("1") works on older versions.
- sum(generator of bools) counts True values.
- z, d = x ^ y, 0 sets both in one line.
"""
