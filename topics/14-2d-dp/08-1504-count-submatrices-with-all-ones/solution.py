"""
1504. Count Submatrices With All Ones  |  Medium  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/count-submatrices-with-all-ones/

Problem: Count the submatrices of a binary matrix that contain only 1s.

Examples:
  [[1,0,1],[1,1,0],[1,1,0]]               -> 13
  [[0,1,1,0],[0,1,1,1],[1,1,1,0]]         -> 24
  [[1,1],[1,1]]                           -> 9
  [[0]]                                   -> 0
  [[1,1,1]]                               -> 6

Approaches:
  1. Enumerate rectangles + 2-D prefix sums   O(m^2 n^2) time, O(mn) space
  2. Heights + walk left  ⭐                  O(m n^2) time, O(n) space   <- go-to
  3. Heights + monotonic stack               O(mn) time, O(n) space
"""


# ---------- Approach 1: Enumerate Rectangles + 2-D Prefix Sums ----------
def num_submat_brute(g: list[list[int]]) -> int:
    m, n = len(g), len(g[0])
    P = [[0] * (n + 1) for _ in range(m + 1)]
    for r in range(m):
        for c in range(n):
            P[r + 1][c + 1] = g[r][c] + P[r][c + 1] + P[r + 1][c] - P[r][c]
    cnt = 0
    for r1 in range(m):
        for c1 in range(n):
            for r2 in range(r1, m):
                for c2 in range(c1, n):
                    s = P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1]
                    cnt += s == (r2 - r1 + 1) * (c2 - c1 + 1)  # all cells are 1
    return cnt


# ---------- Approach 2: Heights + Walk Left ⭐ ----------
def num_submat(mat: list[list[int]]) -> int:
    n, total = len(mat[0]), 0
    h = [0] * n
    for row in mat:
        h = [h[c] + 1 if row[c] else 0 for c in range(n)]  # consecutive 1s ending here
        for c in range(n):
            min_h = h[c]
            k = c
            while k >= 0 and h[k] > 0:  # left edge k, bottom-right (row, c)
                min_h = min(min_h, h[k])
                total += min_h  # one rectangle per possible height
                k -= 1
    return total


# ---------- Approach 3: Heights + Monotonic Stack ----------
def num_submat_stack(mat: list[list[int]]) -> int:
    n, total = len(mat[0]), 0
    h = [0] * n
    for row in mat:
        h = [h[c] + 1 if row[c] else 0 for c in range(n)]
        cnt, st = [0] * n, []  # st: indices with increasing heights
        for c in range(n):
            while st and h[st[-1]] >= h[c]:
                st.pop()
            p = st[-1] if st else -1  # previous strictly smaller
            cnt[c] = (cnt[p] if p >= 0 else 0) + h[c] * (c - p)
            total += cnt[c]
            st.append(c)
    return total


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 0, 1], [1, 1, 0], [1, 1, 0]], [[0, 1, 1, 0], [0, 1, 1, 1], [1, 1, 1, 0]], [[1, 1], [1, 1]],
             [[0]], [[1, 1, 1]]]
    for g in tests:
        print("brute :", num_submat_brute(g))
        print("walk  :", num_submat(g))
        print("stack :", num_submat_stack(g))
        print("---")

"""
Syntax notes (Python):
- `cnt += cond` adds 1 for True and 0 for False (bool is an int subclass).
- Rebuilding h with a list comprehension per row is clearer than in-place updates.
- st[-1] / st.pop() / st.append() use a list as a stack.
"""
