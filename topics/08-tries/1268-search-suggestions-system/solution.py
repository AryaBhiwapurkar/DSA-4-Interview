"""
1268. Search Suggestions System  |  Medium  |  Tries
Link: https://leetcode.com/problems/search-suggestions-system/

Problem: After each typed character of searchWord, return up to 3 products
         (lexicographically smallest) that start with the typed prefix.

Examples:
  ["mobile","mouse","moneypot","monitor","mousepad"], "mouse"
      -> [[mobile,moneypot,monitor],[mobile,moneypot,monitor],[mouse,mousepad],[mouse,mousepad],[mouse,mousepad]]
  ["havana"], "havana"   -> [[havana],[havana],[havana],[havana],[havana],[havana]]
  ["bags","baggage","banner","box","cloths"], "bags"
      -> [[baggage,bags,banner],[baggage,bags,banner],[baggage,bags],[bags]]
  ["havana"], "tatiana"  -> [[],[],[],[],[],[],[]]

Approaches:
  1. Sort + scan per prefix        O(n log n * L + m * n * L) time
  2. Trie with top-3 per node      O(n log n * L + total chars) time, O(total chars) space
  3. Sort + binary search  ⭐      O(n log n * L + m * L log n) time, O(1) extra   <- go-to
"""

from bisect import bisect_left


# ---------- Approach 1: Sort + Scan Per Prefix ----------
def suggested_products_scan(products: list[str], search_word: str) -> list[list[str]]:
    products = sorted(products)
    res = []
    for i in range(1, len(search_word) + 1):
        prefix = search_word[:i]
        res.append([p for p in products if p.startswith(prefix)][:3])
    return res


# ---------- Approach 2: Trie with Top-3 per Node ----------
class TrieNode:
    def __init__(self) -> None:
        self.next: dict[str, "TrieNode"] = {}
        self.top: list[str] = []  # up to 3 smallest words through this node


def suggested_products_trie(products: list[str], search_word: str) -> list[list[str]]:
    root = TrieNode()
    for p in sorted(products):  # sorted insertion: first 3 seen are the smallest
        n = root
        for c in p:
            n = n.next.setdefault(c, TrieNode())
            if len(n.top) < 3:
                n.top.append(p)
    res, n = [], root
    for c in search_word:
        n = n.next.get(c) if n else None  # once missing, stays missing
        res.append(list(n.top) if n else [])
    return res


# ---------- Approach 3: Sort + Binary Search ⭐ ----------
def suggested_products(products: list[str], search_word: str) -> list[list[str]]:
    products = sorted(products)
    res, start, prefix = [], 0, ""
    for c in search_word:
        prefix += c
        start = bisect_left(products, prefix, start)  # block only moves right
        cur = []
        for p in products[start : start + 3]:
            if not p.startswith(prefix):
                break
            cur.append(p)
        res.append(cur)
    return res


# ---------- Driver ----------
def fmt(r: list[list[str]]) -> str:
    return "[" + ",".join("[" + ",".join(g) + "]" for g in r) + "]"


if __name__ == "__main__":
    tests = [
        (["mobile", "mouse", "moneypot", "monitor", "mousepad"], "mouse"),
        (["havana"], "havana"),
        (["bags", "baggage", "banner", "box", "cloths"], "bags"),
        (["havana"], "tatiana"),
    ]
    for products, word in tests:
        print("scan  :", fmt(suggested_products_scan(products, word)))
        print("trie  :", fmt(suggested_products_trie(products, word)))
        print("binary:", fmt(suggested_products(products, word)))
        print("---")

"""
Syntax notes (Python):
- bisect_left(a, x, lo) is lower_bound starting from index lo; it works on strings too.
- str.startswith(prefix) is the prefix test.
- d.setdefault(c, TrieNode()) gets or creates a child in one call (it builds the node every time).
- sorted(products) returns a new list, so the caller's list is untouched.
"""
