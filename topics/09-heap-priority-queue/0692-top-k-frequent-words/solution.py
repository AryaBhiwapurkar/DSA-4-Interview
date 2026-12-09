"""
0692. Top K Frequent Words  |  Medium  |  Heap / Priority Queue
Link: https://leetcode.com/problems/top-k-frequent-words/

Problem: k most frequent words, by frequency desc, ties alphabetical.

Examples:
  ["i","love","leetcode","i","love","coding"], k=2                      -> [i,love]
  ["the","day","is","sunny","the","the","the","sunny","is","is"], k=4   -> [the,is,sunny,day]
  ["c","b","a"], k=2                                                    -> [a,b]
  ["b","a","b","a","c"], k=3                                            -> [a,b,c]

Approaches:
  1. Count + sort              O(n log n) time, O(n) space
  2. Count + size-k heap  ⭐   O(n log k) time, O(n) space   <- go-to
"""

import heapq
from collections import Counter


# ---------- Approach 1: Count + Sort ----------
def top_k_frequent_sort(words: list[str], k: int) -> list[str]:
    cnt = Counter(words)
    return sorted(cnt, key=lambda w: (-cnt[w], w))[:k]


# ---------- Approach 2: Count + Size-k Heap ⭐ ----------
class Entry:
    def __init__(self, count: int, word: str) -> None:
        self.count, self.word = count, word

    def __lt__(self, other: "Entry") -> bool:  # "self is worse": popped first from the min-heap
        if self.count != other.count:
            return self.count < other.count
        return self.word > other.word  # inverted tie: larger word is worse


def top_k_frequent(words: list[str], k: int) -> list[str]:
    pq: list[Entry] = []
    for w, c in Counter(words).items():
        heapq.heappush(pq, Entry(c, w))
        if len(pq) > k:  # evict the worst
            heapq.heappop(pq)
    res = [heapq.heappop(pq).word for _ in range(len(pq))]
    return res[::-1]  # popped worst-first


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(["i", "love", "leetcode", "i", "love", "coding"], 2),
             (["the", "day", "is", "sunny", "the", "the", "the", "sunny", "is", "is"], 4),
             (["c", "b", "a"], 2), (["b", "a", "b", "a", "c"], 3)]
    for w, k in tests:
        print("sort:", top_k_frequent_sort(w, k))
        print("heap:", top_k_frequent(w, k))
        print("---")

"""
Syntax notes (Python):
- A class with __lt__ customises heapq ordering when a key can't be negated (strings).
- sorted(counter, key=lambda w: (-cnt[w], w)) sorts by count desc, then word asc.
- res[::-1] reverses a list (new copy).
"""
