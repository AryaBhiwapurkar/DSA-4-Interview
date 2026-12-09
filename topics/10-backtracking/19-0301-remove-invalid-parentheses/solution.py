"""
0301. Remove Invalid Parentheses  |  Hard  |  Backtracking
Link: https://leetcode.com/problems/remove-invalid-parentheses/

Problem: Remove the minimum number of parentheses to make s valid; return
         all distinct results (printed sorted).

Examples:
  "()())()"    -> ["(())()","()()()"]
  "(a)())()"   -> ["(a())()","(a)()()"]
  ")("         -> [""]
  "x("         -> ["x"]
  "((()"       -> ["()"]
  "n"          -> ["n"]

Approaches:
  1. BFS by number of removals       O(2^n * n) time, O(2^n) space
  2. DFS with removal budgets  ⭐    O(2^n * n) worst time, O(n) recursion   <- go-to
"""


def is_valid(s: str) -> bool:
    open_ = 0
    for c in s:
        if c == "(":
            open_ += 1
        elif c == ")":
            open_ -= 1
            if open_ < 0:
                return False
    return open_ == 0


# ---------- Approach 1: BFS by Number of Removals ----------
def remove_invalid_parentheses_bfs(s: str) -> list[str]:
    level = {s}
    while True:
        found = sorted(t for t in level if is_valid(t))
        if found:  # first level with a valid string is minimal
            return found
        level = {t[:i] + t[i + 1 :] for t in level for i in range(len(t)) if t[i] in "()"}


# ---------- Approach 2: DFS with Removal Budgets ⭐ ----------
def remove_invalid_parentheses(s: str) -> list[str]:
    l = r = 0  # minimum '(' and ')' to remove
    for c in s:
        if c == "(":
            l += 1
        elif c == ")":
            if l > 0:
                l -= 1
            else:
                r += 1
    out: set[str] = set()
    path: list[str] = []

    def dfs(i: int, l: int, r: int, open_: int) -> None:
        if i == len(s):
            if l == r == open_ == 0:
                out.add("".join(path))
            return
        c = s[i]
        if c == "(" and l > 0:
            dfs(i + 1, l - 1, r, open_)  # remove
        if c == ")" and r > 0:
            dfs(i + 1, l, r - 1, open_)  # remove
        if c == ")" and open_ == 0:  # keeping it would be unmatched
            return
        path.append(c)  # keep
        dfs(i + 1, l, r, open_ + (c == "(") - (c == ")"))
        path.pop()

    dfs(0, l, r, 0)
    return sorted(out)


# ---------- Driver ----------
def fmt(v: list[str]) -> str:
    return "[" + ",".join(f'"{x}"' for x in v) + "]"


if __name__ == "__main__":
    for s in ["()())()", "(a)())()", ")(", "x(", "((()", "n"]:
        print("bfs:", fmt(remove_invalid_parentheses_bfs(s)))
        print("dfs:", fmt(remove_invalid_parentheses(s)))
        print("---")

"""
Syntax notes (Python):
- A set comprehension builds the next BFS level and dedupes it in one go.
- Chained equality l == r == open_ == 0 checks all three at once.
- Booleans are ints: open_ + (c == "(") - (c == ")") adjusts the count without branches.
- open_ (trailing underscore) avoids shadowing the built-in open().
"""
