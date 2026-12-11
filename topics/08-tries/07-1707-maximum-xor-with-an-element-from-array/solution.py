"""
1707. Maximum XOR With an Element From Array  |  Hard  |  Tries
Link: https://leetcode.com/problems/maximum-xor-with-an-element-from-array/

Problem: For each query [x, m], max of x XOR nums[j] over nums[j] <= m,
         or -1 if no element is <= m.

Examples:
  nums=[0,1,2,3,4],     queries=[[3,1],[1,3],[5,6]]     -> [3,3,7]
  nums=[5,2,4,6,6,3],   queries=[[12,4],[8,1],[6,3]]    -> [15,-1,5]
  nums=[7],             queries=[[0,7],[0,6]]           -> [7,-1]

Approaches:
  1. Brute force                         O(n*q) time, O(1) extra
  2. Offline sort + binary trie  ⭐      O(n log n + q log q + 30(n+q)), O(30n)   <- go-to
"""

BITS = 30


# ---------- Approach 1: Brute Force ----------
def maximize_xor_brute(nums: list[int], queries: list[list[int]]) -> list[int]:
    return [max((v ^ x for v in nums if v <= m), default=-1) for x, m in queries]


# ---------- Approach 2: Offline Sort + Binary Trie ⭐ ----------
def maximize_xor(nums: list[int], queries: list[list[int]]) -> list[int]:
    trie = [[0, 0]]  # node 0 = root; child 0 means "none"

    def insert(v: int) -> None:
        cur = 0
        for b in range(BITS - 1, -1, -1):
            bit = v >> b & 1
            if not trie[cur][bit]:
                trie[cur][bit] = len(trie)
                trie.append([0, 0])
            cur = trie[cur][bit]

    nums = sorted(nums)
    res = [0] * len(queries)
    i = 0
    for qi in sorted(range(len(queries)), key=lambda k: queries[k][1]):
        x, m = queries[qi]
        while i < len(nums) and nums[i] <= m:  # trie only grows
            insert(nums[i])
            i += 1
        if i == 0:
            res[qi] = -1
            continue
        cur = best = 0
        for b in range(BITS - 1, -1, -1):
            want = (x >> b & 1) ^ 1  # opposite bit sets this XOR bit
            if trie[cur][want]:
                best |= 1 << b
                cur = trie[cur][want]
            else:
                cur = trie[cur][want ^ 1]
        res[qi] = best
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([0, 1, 2, 3, 4], [[3, 1], [1, 3], [5, 6]]), ([5, 2, 4, 6, 6, 3], [[12, 4], [8, 1], [6, 3]]),
             ([7], [[0, 7], [0, 6]])]
    for nums, qs in tests:
        print("brute:", maximize_xor_brute(nums, qs))
        print("trie :", maximize_xor(nums, qs))
        print("---")

"""
Syntax notes (Python):
- max(genexpr, default=-1) handles "no allowed element" without a special case.
- sorted(range(len(q)), key=lambda k: q[k][1]) sorts query indices, keeping original positions.
- A list of [left, right] child indices is a compact binary trie with no node class.
"""
