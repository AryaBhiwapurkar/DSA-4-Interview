"""
1216. Valid Palindrome III  |  Hard  |  2-D Dynamic Programming  (Premium)
Link: https://leetcode.com/problems/valid-palindrome-iii/

Problem: Can s become a palindrome by removing at most k characters?

Examples:
  "abcdeca", 2    -> true
  "abbababa", 1   -> true
  "abc", 1        -> false
  "a", 1          -> true
  "abca", 1       -> true

Approaches:
  1. Two pointers with a deletion budget   O(2^k * n) time, O(k) space
  2. Interval DP (min deletions <= k)  ⭐   O(n^2) time, O(n) space   <- go-to
"""


# ---------- Approach 1: Two Pointers with a Deletion Budget ----------
def is_valid_palindrome_budget(s: str, k: int) -> bool:
    def can_fix(i: int, j: int, k: int) -> bool:
        while i < j and s[i] == s[j]:
            i, j = i + 1, j - 1
        if i >= j:
            return True
        if k == 0:
            return False
        return can_fix(i + 1, j, k - 1) or can_fix(i, j - 1, k - 1)  # delete left or right

    return can_fix(0, len(s) - 1, k)


# ---------- Approach 2: Interval DP ⭐ ----------
def is_valid_palindrome(s: str, k: int) -> bool:
    n = len(s)
    dp = [0] * n  # dp[j] = deletions for s[i..j], current row i
    for i in range(n - 2, -1, -1):
        diag = 0  # old dp[j-1] from row i + 1 (= dp[i+1][j-1])
        for j in range(i + 1, n):
            below = dp[j]  # dp[i+1][j]
            dp[j] = diag if s[i] == s[j] else 1 + min(below, dp[j - 1])  # dp[j-1] is dp[i][j-1]
            diag = below
    return dp[n - 1] <= k


# ---------- Driver ----------
if __name__ == "__main__":
    for s, k in [("abcdeca", 2), ("abbababa", 1), ("abc", 1), ("a", 1), ("abca", 1)]:
        print("budget  :", str(is_valid_palindrome_budget(s, k)).lower())
        print("interval:", str(is_valid_palindrome(s, k)).lower())
        print("---")

"""
Syntax notes (Python):
- i, j = i + 1, j - 1 moves both pointers in one statement.
- `or` short-circuits, so the second branch runs only if the first fails.
- Keep `diag` / `below` names explicit when compressing a 2-D table to one row.
"""
