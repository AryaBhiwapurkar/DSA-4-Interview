"""
0767. Reorganize String  |  Medium  |  Heap / Priority Queue
Link: https://leetcode.com/problems/reorganize-string/

Problem: Rearrange s so no two adjacent letters are equal; "" if impossible.
         (Any valid answer is accepted; ties here go to the smaller letter.)

Examples:
  "aab"     -> "aba"
  "aaab"    -> ""
  "vvvlo"   -> "vlvov"
  "a"       -> "a"
  "aa"      -> ""

Approaches:
  1. Max-heap, pop two  ⭐   O(n log 26) time, O(26) space   <- go-to
  2. Even-index fill         O(n + 26) time, O(26) space
"""

import heapq
from collections import Counter


# ---------- Approach 1: Max-heap, Pop Two ⭐ ----------
def reorganize_string(s: str) -> str:
    pq = [(-c, ch) for ch, c in Counter(s).items()]  # negate: heapq is a min-heap
    heapq.heapify(pq)
    out = []
    while len(pq) >= 2:
        c1, a = heapq.heappop(pq)
        c2, b = heapq.heappop(pq)
        out += [a, b]  # two different letters side by side
        if c1 + 1:
            heapq.heappush(pq, (c1 + 1, a))
        if c2 + 1:
            heapq.heappush(pq, (c2 + 1, b))
    if pq:
        c, a = pq[0]
        if c < -1:  # would have to touch itself
            return ""
        out.append(a)
    return "".join(out)


# ---------- Approach 2: Even-Index Fill ----------
def reorganize_string_even(s: str) -> str:
    n, cnt = len(s), Counter(s)
    top = min(cnt, key=lambda ch: (-cnt[ch], ch))  # most frequent, smallest letter on ties
    if cnt[top] > (n + 1) // 2:
        return ""
    out, idx = [""] * n, 0
    for ch in [top] + sorted(c for c in cnt if c != top):
        for _ in range(cnt[ch]):
            if idx >= n:  # evens full: continue on odds
                idx = 1
            out[idx] = ch
            idx += 2
    return "".join(out)


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["aab", "aaab", "vvvlo", "a", "aa"]:
        print(f'heap: "{reorganize_string(s)}"')
        print(f'even: "{reorganize_string_even(s)}"')
        print("---")

"""
Syntax notes (Python):
- heapq is a min-heap: push (-count, ch) to pop the most frequent; ties pop the smaller ch.
- Counter(s) counts letters; .items() gives (letter, count) pairs.
- min(d, key=lambda k: (-d[k], k)) picks the max count, breaking ties by the smallest key.
- out += [a, b] extends a list in place.
"""
