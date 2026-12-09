"""
0421. Maximum XOR of Two Numbers in an Array  |  Medium  |  Tries
Link: https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/

Problem: Max of nums[i] XOR nums[j] over all pairs (values in [0, 2^31 - 1]).

Examples:
  [3,10,5,25,2,8]                             -> 28
  [14,70,53,83,49,91,36,80,92,51,66,70]       -> 127
  [0]                                         -> 0
  [8,1]                                       -> 9
  [2147483647,0]                              -> 2147483647

Approaches:
  1. All pairs                    O(n^2) time, O(1) space
  2. Binary trie  ⭐              O(31 n) time, O(31 n) space   <- go-to
  3. Prefix set, bit by bit       O(31 n) time, O(n) space
"""


# ---------- Approach 1: All Pairs ----------
def find_maximum_xor_brute(nums: list[int]) -> int:
    return max((a ^ b for i, a in enumerate(nums) for b in nums[i + 1 :]), default=0)


# ---------- Approach 2: Binary Trie ⭐ ----------
def find_maximum_xor(nums: list[int]) -> int:
    trie: list[list[int]] = [[0, 0]]  # flat trie: node 0 = root, 0 = no child
    for x in nums:
        n = 0
        for b in range(30, -1, -1):  # 31 bits, most significant first
            bit = x >> b & 1
            if not trie[n][bit]:
                trie[n][bit] = len(trie)
                trie.append([0, 0])
            n = trie[n][bit]
    best = 0
    for x in nums:
        n = cur = 0
        for b in range(30, -1, -1):
            want = (x >> b & 1) ^ 1  # opposite bit makes this XOR bit 1
            if trie[n][want]:
                cur |= 1 << b
                n = trie[n][want]
            else:
                n = trie[n][want ^ 1]
        best = max(best, cur)
    return best


# ---------- Approach 3: Prefix Set, Bit by Bit ----------
def find_maximum_xor_prefix(nums: list[int]) -> int:
    best = mask = 0
    for b in range(30, -1, -1):
        mask |= 1 << b
        prefixes = {x & mask for x in nums}
        cand = best | 1 << b
        if any(p ^ cand in prefixes for p in prefixes):  # p ^ q == cand  <=>  q == p ^ cand
            best = cand
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[3, 10, 5, 25, 2, 8], [14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70], [0], [8, 1], [2147483647, 0]]
    for v in tests:
        print("brute :", find_maximum_xor_brute(v))
        print("trie  :", find_maximum_xor(v))
        print("prefix:", find_maximum_xor_prefix(v))
        print("---")

"""
Syntax notes (Python):
- Precedence: shifts bind tighter than &, which binds tighter than ^, then |.
  So x >> b & 1 == (x >> b) & 1, and best | 1 << b == best | (1 << b).
- max(gen, default=0) handles an empty generator (a single number).
- range(30, -1, -1) counts down from 30 to 0 inclusive.
"""
