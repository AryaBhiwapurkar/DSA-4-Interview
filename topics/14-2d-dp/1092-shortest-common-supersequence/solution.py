"""
1092. Shortest Common Supersequence  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/shortest-common-supersequence/

Problem: Shortest string that has both a and b as subsequences (any valid one).

Examples (both approaches use the same tie-break, so they print the same string):
  "abac", "cab"             -> "cabac"     (length 5)
  "aaaaaaaa", "aaaaaaaa"    -> "aaaaaaaa"  (length 8)
  "abc", "def"              -> "abcdef"    (length 6, no shared letters)
  "ace", "abcde"            -> "abcde"     (length 5, one contains the other)

Approaches:
  1. DP over suffix strings        O(m*n*(m+n)) time, O(m*n*(m+n)) space
  2. LCS table + walk  ⭐          O(m*n) time, O(m*n) space   <- go-to
"""


# ---------- Approach 1: DP Over Suffix Strings ----------
def shortest_common_supersequence_strings(a: str, b: str) -> str:
    m, n = len(a), len(b)
    scs = [[""] * (n + 1) for _ in range(m + 1)]
    for i in range(m, -1, -1):
        for j in range(n, -1, -1):
            if i == m:
                scs[i][j] = b[j:]
            elif j == n:
                scs[i][j] = a[i:]
            elif a[i] == b[j]:
                scs[i][j] = a[i] + scs[i + 1][j + 1]
            else:
                x, y = a[i] + scs[i + 1][j], b[j] + scs[i][j + 1]
                scs[i][j] = x if len(x) <= len(y) else y  # tie: prefer a's char
    return scs[0][0]


# ---------- Approach 2: LCS Table + Walk ⭐ ----------
def shortest_common_supersequence(a: str, b: str) -> str:
    m, n = len(a), len(b)
    lcs = [[0] * (n + 1) for _ in range(m + 1)]  # LCS of suffixes a[i:], b[j:]
    for i in range(m - 1, -1, -1):
        for j in range(n - 1, -1, -1):
            lcs[i][j] = lcs[i + 1][j + 1] + 1 if a[i] == b[j] else max(lcs[i + 1][j], lcs[i][j + 1])
    out, i, j = [], 0, 0
    while i < m and j < n:
        if a[i] == b[j]:  # shared char, written once
            out.append(a[i])
            i += 1
            j += 1
        elif lcs[i + 1][j] >= lcs[i][j + 1]:  # skipping a[i] keeps the LCS
            out.append(a[i])
            i += 1
        else:
            out.append(b[j])
            j += 1
    return "".join(out) + a[i:] + b[j:]  # leftovers


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("abac", "cab"), ("aaaaaaaa", "aaaaaaaa"), ("abc", "def"), ("ace", "abcde")]
    for a, b in tests:
        s1, s2 = shortest_common_supersequence_strings(a, b), shortest_common_supersequence(a, b)
        print("strings :", s1, "len", len(s1))
        print("lcsWalk :", s2, "len", len(s2))
        print("---")

"""
Syntax notes (Python):
- Build the answer in a list and "".join(out) once: repeated += on str can be quadratic.
- Slicing past the end (a[len(a):]) is "" with no error, which handles the leftovers.
- range(m - 1, -1, -1) iterates backwards down to 0 for suffix DP.
"""
