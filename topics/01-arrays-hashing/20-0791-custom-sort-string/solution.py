"""
0791. Custom Sort String  |  Medium  |  Arrays & Hashing
Link: https://leetcode.com/problems/custom-sort-string/

Problem: Permute s so its letters follow the custom order string; letters not
         in order can go anywhere (here: at the end, in s's original order).

Examples:
  order="cba",   s="abcd"   -> cbad
  order="bcafg", s="abcd"   -> bcad
  order="kqep",  s="pekeq"  -> kqeep
  order="abc",   s="xyz"    -> xyz
  order="ab",    s="bbaa"   -> aabb

Approaches:
  1. Sort with a rank comparator    O(n log n) time, O(n) space
  2. Count and emit  ⭐             O(n + 26) time, O(26) space   <- go-to
"""

from collections import Counter


# ---------- Approach 1: Sort with a Rank Comparator ----------
def custom_sort_string_sort(order: str, s: str) -> str:
    rank = {c: i for i, c in enumerate(order)}
    return "".join(sorted(s, key=lambda c: rank.get(c, 26)))  # stable: leftovers keep s's order


# ---------- Approach 2: Count and Emit ⭐ ----------
def custom_sort_string(order: str, s: str) -> str:
    cnt = Counter(s)
    out = []
    for c in order:
        out.append(c * cnt.pop(c, 0))  # pop so leftovers are what remains
    out.extend(c for c in s if c in cnt)  # letters not in order, original order
    return "".join(out)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("cba", "abcd"), ("bcafg", "abcd"), ("kqep", "pekeq"), ("abc", "xyz"), ("ab", "bbaa")]
    for order, s in tests:
        print("sort :", custom_sort_string_sort(order, s))
        print("count:", custom_sort_string(order, s))
        print("---")

"""
Syntax notes (Python):
- sorted(s, key=...) is stable, so equal keys keep their original order.
- Counter.pop(key, 0) removes and returns a count, defaulting to 0 when absent.
- c * k repeats a character k times ("" when k == 0).
"""
