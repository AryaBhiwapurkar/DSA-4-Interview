"""
1541. Minimum Insertions to Balance a Parentheses String  |  Medium  |  Stack
Link: https://leetcode.com/problems/minimum-insertions-to-balance-a-parentheses-string/

Problem: Each '(' must be closed by two consecutive ')'. Return the minimum
         number of insertions that balance the string.

Examples:
  "(()))"     -> 1
  "())"       -> 0
  "))())("    -> 3
  "()()))"    -> 3   (lone ')' before a new '(')
  ")))))))"   -> 5
  "((("       -> 6

Approaches:
  1. Stack of open brackets      O(n) time, O(n) space
  2. Owed-')' counter  ⭐        O(n) time, O(1) space   <- go-to
"""


# ---------- Approach 1: Stack of Open Brackets ----------
def min_insertions_stack(s: str) -> int:
    st: list[str] = []
    res, i, n = 0, 0, len(s)
    while i < n:
        if s[i] == "(":
            st.append("(")
        else:
            if i + 1 < n and s[i + 1] == ")":  # consume a "))" pair
                i += 1
            else:
                res += 1  # insert the missing ')'
            if st:
                st.pop()
            else:
                res += 1  # insert a '(' before the pair
        i += 1
    return res + 2 * len(st)


# ---------- Approach 2: Owed-')' Counter ⭐ ----------
def min_insertions(s: str) -> int:
    need = res = 0  # need = ')' still owed
    for c in s:
        if c == "(":
            if need % 2:  # a lone ')' can't be split from its pair
                res += 1
                need -= 1
            need += 2
        else:
            need -= 1
            if need < 0:
                res += 1  # insert '(' before this ')'
                need = 1  # that '(' still owes one ')'
    return res + need


# ---------- Driver ----------
if __name__ == "__main__":
    tests = ["(()))", "())", "))())(", "()()))", ")))))))", "((("]
    for s in tests:
        print("stack  :", min_insertions_stack(s))
        print("counter:", min_insertions(s))
        print("---")

"""
Syntax notes (Python):
- `need = res = 0` chains one value into two names.
- A while loop is used in approach 1 because the index sometimes jumps by 2.
- `if need % 2:` treats a non-zero remainder as True.
"""
