"""
1095. Find in Mountain Array  |  Hard  |  Binary Search
Link: https://leetcode.com/problems/find-in-mountain-array/

Problem: Read a mountain array only via get(k) / length() (<= 100 gets).
         Return the smallest index with value == target, or -1.

Examples (calls = number of get() calls made by the go-to):
  [1,2,3,4,5,3,1], target 3      -> 2
  [0,1,2,4,2,1], target 3        -> -1
  [3,5,3,2,0], target 3          -> 0
  [1,5,2], target 2              -> 2
  [1,2,5,3], target 5            -> 2

Approaches:
  1. Linear scan                  O(n) time and calls, O(1) space
  2. Three binary searches  ⭐    O(log n) time and calls, O(1) space   <- go-to
"""


class MountainArray:
    """Minimal stand-in for LeetCode's interface; counts get() calls."""

    def __init__(self, a: list[int]) -> None:
        self.a, self.calls = a, 0

    def get(self, k: int) -> int:
        self.calls += 1
        return self.a[k]

    def length(self) -> int:
        return len(self.a)


# ---------- Approach 1: Linear Scan ----------
def find_in_mountain_array_linear(target: int, m: MountainArray) -> int:
    return next((i for i in range(m.length()) if m.get(i) == target), -1)


# ---------- Approach 2: Three Binary Searches ⭐ ----------
def find_in_mountain_array(target: int, m: MountainArray) -> int:
    n = m.length()
    lo, hi = 0, n - 1
    while lo < hi:  # peak by slope
        mid = (lo + hi) // 2
        if m.get(mid) < m.get(mid + 1):
            lo = mid + 1
        else:
            hi = mid
    peak = lo
    lo, hi = 0, peak  # ascending side first: smaller indices
    while lo <= hi:
        mid = (lo + hi) // 2
        v = m.get(mid)  # cache: each get costs a call
        if v == target:
            return mid
        if v < target:
            lo = mid + 1
        else:
            hi = mid - 1
    lo, hi = peak + 1, n - 1  # descending side: comparison flipped
    while lo <= hi:
        mid = (lo + hi) // 2
        v = m.get(mid)
        if v == target:
            return mid
        if v > target:
            lo = mid + 1
        else:
            hi = mid - 1
    return -1


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([1, 2, 3, 4, 5, 3, 1], 3), ([0, 1, 2, 4, 2, 1], 3), ([3, 5, 3, 2, 0], 3), ([1, 5, 2], 2), ([1, 2, 5, 3], 5)]
    for a, t in tests:
        print("linear:", find_in_mountain_array_linear(t, MountainArray(a)))
        m = MountainArray(a)
        r = find_in_mountain_array(t, m)
        print(f"binary: {r} (calls {m.calls})")
        print("---")

"""
Syntax notes (Python):
- next((genexpr), -1) returns the first match or a default without a loop.
- self.a, self.calls = a, 0 sets two attributes in one tuple assignment.
- A tiny class with a call counter makes the API-cost constraint visible in the driver.
"""
