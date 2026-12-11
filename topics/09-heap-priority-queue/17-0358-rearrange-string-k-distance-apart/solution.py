"""
0358. Rearrange String k Distance Apart  |  Hard  |  Heap / Priority Queue  (Premium)
Link: https://leetcode.com/problems/rearrange-string-k-distance-apart/

Problem: Rearrange s so equal letters are at least k apart; "" if impossible.
         (Any valid answer; ties here go to the smaller letter.)

Examples:
  "aabbcc",   k=3   -> "abcabc"
  "aaabc",    k=3   -> ""
  "aaadbbcc", k=2   -> "abacabcd"
  "aab",      k=2   -> "aba"
  "aa",       k=0   -> "aa"

Approaches:
  1. Greedy scan of 26 letters per position   O(26 n) time, O(26) space
  2. Max-heap + cooldown queue  ⭐            O(n log 26) time, O(26) space   <- go-to
"""

import heapq
from collections import Counter, deque
from string import ascii_lowercase


# ---------- Approach 1: Greedy Scan of 26 Letters per Position ----------
def rearrange_string_scan(s: str, k: int) -> str:
    if k <= 1:
        return s
    cnt, next_ok, out = Counter(s), {}, []
    for i in range(len(s)):
        best = None
        for c in ascii_lowercase:
            if cnt[c] and next_ok.get(c, 0) <= i and (best is None or cnt[c] > cnt[best]):
                best = c
        if best is None:  # every remaining letter is still cooling
            return ""
        out.append(best)
        cnt[best] -= 1
        next_ok[best] = i + k
    return "".join(out)


# ---------- Approach 2: Max-heap + Cooldown Queue ⭐ ----------
def rearrange_string(s: str, k: int) -> str:
    if k <= 1:
        return s
    pq = [(-c, ch) for ch, c in Counter(s).items()]  # (-count, letter): ties -> smaller letter
    heapq.heapify(pq)
    cooling: deque[tuple[int, str]] = deque()  # (-count left, letter), in placement order
    out = []
    while pq:
        c, ch = heapq.heappop(pq)
        out.append(ch)
        cooling.append((c + 1, ch))
        if len(cooling) >= k:  # front was placed k positions ago
            front = cooling.popleft()
            if front[0] < 0:
                heapq.heappush(pq, front)
    return "".join(out) if len(out) == len(s) else ""  # heap emptied while letters were cooling


# ---------- Driver ----------
if __name__ == "__main__":
    for s, k in [("aabbcc", 3), ("aaabc", 3), ("aaadbbcc", 2), ("aab", 2), ("aa", 0)]:
        print(f'scan: "{rearrange_string_scan(s, k)}"')
        print(f'heap: "{rearrange_string(s, k)}"')
        print("---")

"""
Syntax notes (Python):
- deque.append / popleft is an O(1) FIFO queue.
- Counter returns 0 for missing keys, so cnt[c] is safe for every letter.
- string.ascii_lowercase iterates 'a'..'z' in order (ties go to the smaller letter).
"""
