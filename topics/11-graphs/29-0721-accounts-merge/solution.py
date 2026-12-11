"""
0721. Accounts Merge  |  Medium  |  Graphs
Link: https://leetcode.com/problems/accounts-merge/

Problem: Accounts = [name, emails...]. Accounts sharing an email belong to one
         person. Return each person as [name, sorted emails] (printed sorted).

Examples:
  [["John","johnsmith@mail.com","john_newyork@mail.com"],["John","johnsmith@mail.com","john00@mail.com"],
   ["Mary","mary@mail.com"],["John","johnnybravo@mail.com"]]
    -> [["John","john00@mail.com","john_newyork@mail.com","johnsmith@mail.com"],["John","johnnybravo@mail.com"],["Mary","mary@mail.com"]]
  [["Gabe","Gabe0@m.co","Gabe3@m.co","Gabe1@m.co"],["Kevin","Kevin3@m.co","Kevin5@m.co","Kevin0@m.co"],
   ["Ethan","Ethan5@m.co","Ethan4@m.co","Ethan0@m.co"],["Hanzo","Hanzo3@m.co","Hanzo1@m.co","Hanzo0@m.co"],
   ["Fern","Fern5@m.co","Fern1@m.co","Fern0@m.co"]]
    -> each account with its emails sorted (no merges)
  [["A","a","b"],["A","c","d"],["A","b","c"]]   -> [["A","a","b","c","d"]]   (merge through a third account)

Approaches:
  1. DFS on the email graph          O(E log E) time, O(E) space
  2. Union-Find over accounts  ⭐    O(E log E) time, O(E) space   <- go-to
"""

from collections import defaultdict


# ---------- Approach 1: DFS on the Email Graph ----------
def accounts_merge_dfs(accounts: list[list[str]]) -> list[list[str]]:
    adj, name = defaultdict(list), {}
    for acc in accounts:
        for e in acc[1:]:
            name[e] = acc[0]
            adj[acc[1]].append(e)  # star: first email <-> every other email
            adj[e].append(acc[1])
    seen, res = set(), []
    for email in name:
        if email in seen:
            continue
        group, stack = [], [email]
        seen.add(email)
        while stack:
            e = stack.pop()
            group.append(e)
            for nb in adj[e]:
                if nb not in seen:
                    seen.add(nb)
                    stack.append(nb)
        res.append([name[email]] + sorted(group))
    return sorted(res)  # LeetCode accepts any order; sort for stable printing


# ---------- Approach 2: Union-Find over Accounts ⭐ ----------
def accounts_merge(accounts: list[list[str]]) -> list[list[str]]:
    parent = list(range(len(accounts)))

    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]  # path halving
            x = parent[x]
        return x

    owner: dict[str, int] = {}  # email -> first account that had it
    for i, acc in enumerate(accounts):
        for e in acc[1:]:
            if e in owner:
                parent[find(owner[e])] = find(i)  # shared email links the two accounts
            else:
                owner[e] = i
    groups = defaultdict(list)
    for e, i in owner.items():
        groups[find(i)].append(e)
    return sorted([accounts[root][0]] + sorted(emails) for root, emails in groups.items())


# ---------- Driver ----------
def fmt(a: list[list[str]]) -> str:
    return "[" + ",".join("[" + ",".join(f'"{x}"' for x in acc) + "]" for acc in a) + "]"


if __name__ == "__main__":
    tests = [
        [["John", "johnsmith@mail.com", "john_newyork@mail.com"], ["John", "johnsmith@mail.com", "john00@mail.com"],
         ["Mary", "mary@mail.com"], ["John", "johnnybravo@mail.com"]],
        [["Gabe", "Gabe0@m.co", "Gabe3@m.co", "Gabe1@m.co"], ["Kevin", "Kevin3@m.co", "Kevin5@m.co", "Kevin0@m.co"],
         ["Ethan", "Ethan5@m.co", "Ethan4@m.co", "Ethan0@m.co"], ["Hanzo", "Hanzo3@m.co", "Hanzo1@m.co", "Hanzo0@m.co"],
         ["Fern", "Fern5@m.co", "Fern1@m.co", "Fern0@m.co"]],
        [["A", "a", "b"], ["A", "c", "d"], ["A", "b", "c"]]]
    for t in tests:
        print("dfs:", fmt(accounts_merge_dfs(t)))
        print("dsu:", fmt(accounts_merge(t)))
        print("---")

"""
Syntax notes (Python):
- defaultdict(list) builds adjacency and buckets without "if key not in" checks.
- Path halving (parent[x] = parent[parent[x]]) keeps find iterative and near O(1).
- [name] + sorted(emails) builds the output row; sorted() on lists of lists compares element-wise.
"""
