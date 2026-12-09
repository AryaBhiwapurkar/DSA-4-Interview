"""
0305. Number of Islands II  |  Hard  |  Graphs  (Premium)
Link: https://leetcode.com/problems/number-of-islands-ii/

Problem: Add land cells one at a time to an all-water m x n grid; report
         the island count after each addition.

Examples:
  m=3, n=3, [[0,0],[0,1],[1,2],[2,1]]   -> [1,1,2,3]
  m=1, n=1, [[0,0]]                     -> [1]
  m=3, n=3, [[0,0],[0,1],[1,2],[1,2]]   -> [1,1,2,2]
  m=2, n=2, [[0,0],[1,1],[0,1]]         -> [1,2,1]

Approaches:
  1. Recount with BFS after each add   O(k * mn) time, O(mn) space
  2. Union-Find  ⭐                    O(mn + k * alpha) time, O(mn) space   <- go-to
"""

from collections import deque

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: Recount with BFS After Each Add ----------
def num_islands2_bfs(m: int, n: int, positions: list[list[int]]) -> list[int]:
    land, res = set(), []
    for r, c in positions:
        land.add((r, c))
        seen, count = set(), 0
        for cell in land:
            if cell in seen:
                continue
            count += 1
            seen.add(cell)
            q = deque([cell])
            while q:
                x, y = q.popleft()
                for dx, dy in DIRS:
                    nb = (x + dx, y + dy)
                    if nb in land and nb not in seen:
                        seen.add(nb)
                        q.append(nb)
        res.append(count)
    return res


# ---------- Approach 2: Union-Find ⭐ ----------
def num_islands2(m: int, n: int, positions: list[list[int]]) -> list[int]:
    parent = [-1] * (m * n)  # -1 = water

    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    res, count = [], 0
    for r, c in positions:
        cid = r * n + c
        if parent[cid] != -1:  # already land
            res.append(count)
            continue
        parent[cid] = cid
        count += 1  # new island on its own
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n and parent[nr * n + nc] != -1:
                a, b = find(cid), find(nr * n + nc)
                if a != b:
                    parent[b] = a
                    count -= 1  # two islands merged
        res.append(count)
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(3, 3, [[0, 0], [0, 1], [1, 2], [2, 1]]), (1, 1, [[0, 0]]), (3, 3, [[0, 0], [0, 1], [1, 2], [1, 2]]),
             (2, 2, [[0, 0], [1, 1], [0, 1]])]
    for m, n, pos in tests:
        print("bfs:", num_islands2_bfs(m, n, pos))
        print("dsu:", num_islands2(m, n, pos))
        print("---")

"""
Syntax notes (Python):
- A set of (r, c) tuples is a sparse grid: membership test = "is land".
- parent = [-1] * (m * n) uses -1 for water since 0 is a valid cell id.
- Path halving in find keeps it iterative (no recursion limit issues).
"""
