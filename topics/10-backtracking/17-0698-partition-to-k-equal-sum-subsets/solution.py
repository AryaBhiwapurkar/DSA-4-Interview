"""
0698. Partition to K Equal Sum Subsets  |  Medium  |  Backtracking
Link: https://leetcode.com/problems/partition-to-k-equal-sum-subsets/

Problem: Can nums be split into k non-empty subsets with equal sums?

Examples:
  [4,3,2,3,5,2,1], k=4                      -> true
  [1,2,3,4], k=3                            -> false
  [2,2,2,2,3,4,5], k=4                      -> false
  [1,1,1,1], k=4                            -> true
  [10,10,10,7,7,7,7,7,7,6,6,6], k=3         -> true

Approaches:
  1. Bucket backtracking         O(k^n) worst time, O(n + k) space
  2. Bitmask DP  ⭐              O(n * 2^n) time, O(2^n) space   <- go-to
"""


# ---------- Approach 1: Bucket Backtracking ----------
def can_partition_k_subsets_buckets(nums: list[int], k: int) -> bool:
    total = sum(nums)
    if total % k:
        return False
    target = total // k
    nums = sorted(nums, reverse=True)  # big first: fail fast
    if nums[0] > target:
        return False
    bucket = [0] * k

    def place(i: int) -> bool:
        if i == len(nums):  # every number placed without overflow
            return True
        for b in range(k):
            if bucket[b] + nums[i] > target:
                continue
            bucket[b] += nums[i]
            if place(i + 1):
                return True
            bucket[b] -= nums[i]
            if bucket[b] == 0:  # other empty buckets are identical: skip them
                break
        return False

    return place(0)


# ---------- Approach 2: Bitmask DP ⭐ ----------
def can_partition_k_subsets(nums: list[int], k: int) -> bool:
    n, total = len(nums), sum(nums)
    if total % k:
        return False
    target = total // k
    dp = [-1] * (1 << n)  # remainder in the current subset, -1 = unreachable
    dp[0] = 0
    for mask in range(1 << n):
        if dp[mask] < 0:
            continue
        for i in range(n):
            if mask >> i & 1 or dp[mask] + nums[i] > target:  # used, or doesn't fit
                continue
            dp[mask | 1 << i] = (dp[mask] + nums[i]) % target
    return dp[-1] == 0


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([4, 3, 2, 3, 5, 2, 1], 4), ([1, 2, 3, 4], 3), ([2, 2, 2, 2, 3, 4, 5], 4), ([1, 1, 1, 1], 4),
             ([10, 10, 10, 7, 7, 7, 7, 7, 7, 6, 6, 6], 3)]
    for nums, k in tests:
        print("buckets:", str(can_partition_k_subsets_buckets(nums, k)).lower())
        print("bitmask:", str(can_partition_k_subsets(nums, k)).lower())
        print("---")

"""
Syntax notes (Python):
- sorted(nums, reverse=True) sorts descending without touching the caller's list.
- dp[-1] is the full mask (1 << n) - 1.
- mask >> i & 1 or ...: shifts bind tighter than &, which binds tighter than `or`.
"""
