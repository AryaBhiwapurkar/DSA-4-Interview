"""
1248. Count Number of Nice Subarrays  |  Medium  |  Sliding Window
Link: https://leetcode.com/problems/count-number-of-nice-subarrays/

Problem: Count subarrays containing exactly k odd numbers.

Examples:
  [1,1,2,1,1], k=3                 -> 2
  [2,4,6], k=1                     -> 0
  [2,2,2,1,2,2,1,2,2,2], k=2       -> 16
  [1], k=1                         -> 1

Approaches:
  1. Brute force                        O(n^2) time, O(1) space
  2. Prefix odd counts + hashmap        O(n) time, O(n) space
  3. atMost(k) - atMost(k-1)  ⭐        O(n) time, O(1) space   <- go-to
"""

from collections import Counter


# ---------- Approach 1: Brute Force ----------
def number_of_subarrays_brute(nums: list[int], k: int) -> int:
    cnt = 0
    for i in range(len(nums)):
        odds = 0
        for j in range(i, len(nums)):
            odds += nums[j] & 1
            if odds == k:
                cnt += 1
            elif odds > k:
                break
    return cnt


# ---------- Approach 2: Prefix Odd Counts + Hashmap ----------
def number_of_subarrays_prefix(nums: list[int], k: int) -> int:
    freq = Counter({0: 1})  # empty prefix
    cnt = c = 0
    for x in nums:
        c += x & 1
        cnt += freq[c - k]  # Counter returns 0 for missing keys
        freq[c] += 1
    return cnt


# ---------- Approach 3: atMost(k) - atMost(k-1) ⭐ ----------
def number_of_subarrays(nums: list[int], k: int) -> int:
    def at_most(k: int) -> int:
        if k < 0:
            return 0
        cnt = l = odds = 0
        for r, x in enumerate(nums):
            odds += x & 1
            while odds > k:
                odds -= nums[l] & 1
                l += 1
            cnt += r - l + 1  # every subarray ending at r with start >= l
        return cnt

    return at_most(k) - at_most(k - 1)


# ---------- Driver ----------
if __name__ == "__main__":
    for v, k in [([1, 1, 2, 1, 1], 3), ([2, 4, 6], 1), ([2, 2, 2, 1, 2, 2, 1, 2, 2, 2], 2), ([1], 1)]:
        print("brute :", number_of_subarrays_brute(v, k))
        print("prefix:", number_of_subarrays_prefix(v, k))
        print("atMost:", number_of_subarrays(v, k))
        print("---")

"""
Syntax notes (Python):
- Counter({0: 1}) seeds the empty prefix; reading a missing key gives 0 without inserting.
- x & 1 extracts parity (works for negatives too in Python).
- A nested helper can shadow the outer k: at_most(k) uses its own parameter.
"""
