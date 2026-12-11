"""
0770. Basic Calculator IV  |  Hard  |  Stack
Link: https://leetcode.com/problems/basic-calculator-iv/

Problem: Simplify an expression with integers, variables, + - * and parentheses,
         substituting known variables. Output terms sorted by degree desc, then
         lexicographically; constant last; zero terms omitted.

Examples:
  "e + 8 - a + 5", e=1                                  -> ["-1*a","14"]
  "e - 8 + temperature - pressure", e=1, temperature=12 -> ["-1*pressure","5"]
  "(e + 8) * (e - 8)"                                   -> ["1*e*e","-64"]
  "7 - 7"                                               -> []
  "a * b * c + b * a * c * 4"                           -> ["5*a*b*c"]

Approaches:
  1. Recursive descent with polynomials                  time grows with term count
  2. Operator / operand stacks with polynomials  ⭐      same, O(terms) space   <- go-to
"""

from collections import defaultdict

Poly = dict[tuple[str, ...], int]  # sorted variable tuple -> coefficient


def add(p: Poly, q: Poly, sign: int = 1) -> Poly:
    r = defaultdict(int, p)
    for k, c in q.items():
        r[k] += sign * c
    return dict(r)


def mul(p: Poly, q: Poly) -> Poly:
    r = defaultdict(int)
    for k1, c1 in p.items():
        for k2, c2 in q.items():
            r[tuple(sorted(k1 + k2))] += c1 * c2  # sorted key: a*b == b*a
    return dict(r)


def tokenize(expr: str) -> list[str]:
    toks, i = [], 0
    while i < len(expr):
        c = expr[i]
        if c == " ":
            i += 1
        elif c.isalnum():
            j = i
            while j < len(expr) and expr[j].isalnum():
                j += 1
            toks.append(expr[i:j])
            i = j
        else:  # ( ) + - *
            toks.append(c)
            i += 1
    return toks


def atom(tok: str, env: dict[str, int]) -> Poly:
    if tok.isdigit():
        return {(): int(tok)}
    if tok in env:
        return {(): env[tok]}
    return {(tok,): 1}


def fmt(p: Poly) -> list[str]:
    terms = sorted(((k, c) for k, c in p.items() if c), key=lambda kc: (-len(kc[0]), kc[0]))
    return [str(c) + "".join("*" + v for v in k) for k, c in terms]


# ---------- Approach 1: Recursive Descent with Polynomials ----------
def basic_calculator_iv_rd(expression: str, evalvars: list[str], evalints: list[int]) -> list[str]:
    toks, env, pos = tokenize(expression), dict(zip(evalvars, evalints)), [0]

    def peek() -> str | None:
        return toks[pos[0]] if pos[0] < len(toks) else None

    def take() -> str:
        pos[0] += 1
        return toks[pos[0] - 1]

    def expr() -> Poly:
        p = term()
        while peek() in ("+", "-"):
            sign = 1 if take() == "+" else -1
            p = add(p, term(), sign)
        return p

    def term() -> Poly:
        p = factor()
        while peek() == "*":
            take()
            p = mul(p, factor())
        return p

    def factor() -> Poly:
        t = take()
        if t == "(":
            p = expr()
            take()  # ')'
            return p
        return atom(t, env)

    return fmt(expr())


# ---------- Approach 2: Operator / Operand Stacks with Polynomials ⭐ ----------
def basic_calculator_iv(expression: str, evalvars: list[str], evalints: list[int]) -> list[str]:
    env = dict(zip(evalvars, evalints))
    prec = {"+": 1, "-": 1, "*": 2}
    vals: list[Poly] = []
    ops: list[str] = []

    def apply() -> None:
        op, b, a = ops.pop(), vals.pop(), vals.pop()
        vals.append(mul(a, b) if op == "*" else add(a, b, 1 if op == "+" else -1))

    for t in tokenize(expression):
        if t == "(":
            ops.append(t)
        elif t == ")":
            while ops[-1] != "(":
                apply()
            ops.pop()
        elif t in prec:
            while ops and ops[-1] != "(" and prec[ops[-1]] >= prec[t]:  # left-associative
                apply()
            ops.append(t)
        else:
            vals.append(atom(t, env))
    while ops:
        apply()
    return fmt(vals[-1]) if vals else []


# ---------- Driver ----------
def show(terms: list[str]) -> str:
    return "[" + ",".join(f'"{t}"' for t in terms) + "]"


if __name__ == "__main__":
    tests = [("e + 8 - a + 5", ["e"], [1]),
             ("e - 8 + temperature - pressure", ["e", "temperature"], [1, 12]),
             ("(e + 8) * (e - 8)", [], []),
             ("7 - 7", [], []),
             ("a * b * c + b * a * c * 4", [], [])]
    for e, vs, xs in tests:
        print("descent:", show(basic_calculator_iv_rd(e, vs, xs)))
        print("stacks :", show(basic_calculator_iv(e, vs, xs)))
        print("---")

"""
Syntax notes (Python):
- dict[tuple[str, ...], int] keys must be hashable: tuples work, lists don't.
- defaultdict(int, p) copies p and returns 0 for missing keys.
- sorted(..., key=lambda kc: (-len(kc[0]), kc[0])) sorts by degree desc, then names.
- A one-element list (pos = [0]) lets nested functions advance a shared index.
"""
