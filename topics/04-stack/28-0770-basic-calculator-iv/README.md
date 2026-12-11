---
number: 770
title: Basic Calculator IV
difficulty: Hard
topic: Stack
pattern: Expression evaluation with polynomial operands (operator + operand stacks)
link: https://leetcode.com/problems/basic-calculator-iv/
lists: [Interview Extras]
followup_of: ["0772 Basic Calculator III"]
related: ["0772 Basic Calculator III", "0224 Basic Calculator", "0227 Basic Calculator II"]
---

# 0770. Basic Calculator IV

## ⚡ 30-Second Summary
**Pattern:** Standard expression evaluation, but the values are polynomials
**Key insight:** Represent a value as a map from a **sorted tuple of variable names** (the monomial) to its coefficient: `{(): 14, ("a",): -1}`. Numbers and known variables become constants, unknown variables become `{(v,): 1}`. Then +, −, * on these maps plug into the usual two-stack (or recursive descent) evaluator from Basic Calculator III. Finally drop zero terms and sort by degree descending, then lexicographically.
**Go-to:** Two stacks + polynomial maps; time grows with the number of terms produced

## Problem
Evaluate an expression with non-negative integers, lowercase variables, `+`, `-`, `*` and parentheses (tokens separated by spaces). Some variables have given values. Return the simplified polynomial as a list of terms like `"-2*a*b"`: highest degree first, ties in lexicographic order of the variable list, the constant last, zero-coefficient terms omitted. [LeetCode](https://leetcode.com/problems/basic-calculator-iv/)

**Examples:**
```
Input:  expression = "e + 8 - a + 5", evalvars = ["e"], evalints = [1]
Output: ["-1*a","14"]
Why:    With e = 1 the constants add to 1 + 8 + 5 = 14, and -a stays symbolic.

Input:  expression = "e - 8 + temperature - pressure", evalvars = ["e","temperature"], evalints = [1,12]
Output: ["-1*pressure","5"]
Why:    1 - 8 + 12 = 5, and only pressure remains unknown.

Input:  expression = "(e + 8) * (e - 8)", evalvars = [], evalints = []
Output: ["1*e*e","-64"]
Why:    (e+8)(e-8) = e² - 64; the e terms cancel.
```

**Constraints:**
- Expression length ≤ 250; coefficients stay within 32-bit in the tests.
- Variables are lowercase words; every token is separated by spaces, parentheses may touch tokens.

## Hints
<details><summary>Hint 1</summary>
Ignore the variables for a moment: this is Basic Calculator III. What kind of value would let the same algorithm work with variables?
</details>
<details><summary>Hint 2</summary>
A polynomial: a map from monomial to coefficient. How do you make "a*b" and "b*a" the same key?
</details>
<details><summary>Hint 3</summary>
Key = sorted tuple of variable names. Add/subtract by merging coefficients; multiply by combining every pair of terms (concatenate and sort the keys, multiply coefficients). Evaluate with operator/operand stacks (* binds tighter), then filter zeros and sort by (−degree, key).
</details>

## Clarifying Questions
- Can a variable appear in both the expression and evalvars? (Yes: substitute its value.)
- Is there unary minus? (No; `-` is always binary.)
- How are terms ordered? (Degree descending, then lexicographically by the variable list; constant last.)

## Example Walkthrough
"(e + 8) * (e - 8)": left = {(e):1, ():8}, right = {(e):1, ():−8}. Product: e·e → (e,e): 1; e·(−8) + 8·e → (e): 0; 8·(−8) → (): −64. Drop the zero → ["1*e*e", "-64"].

## Approaches

### 1. Recursive Descent with Polynomials: time = O(tokens + terms² per multiplication), O(terms) space
expr = term {(+|−) term}; term = factor {* factor}; factor = number | variable | ( expr ). Each returns a polynomial map.

### 2. Operator / Operand Stacks with Polynomials ⭐ Go-to: same time, O(terms) space
The classic two-stack evaluator: on an operator, apply pending operators of greater or equal precedence; `(` and `)` delimit.
**Why it's the go-to:** it's the same evaluator as Basic Calculator III; only the value type and three small polynomial helpers are new.

## Dry Run (Approach 2)
"e + 8 - a + 5" with e = 1.

| token | operand stack (top last) | operator stack | action |
|-------|--------------------------|----------------|--------|
| e | {():1} | | e is known |
| + | {():1} | + | |
| 8 | {():1}, {():8} | + | |
| - | {():9} | − | apply + first (equal precedence) |
| a | {():9}, {(a):1} | − | a is unknown |
| + | {():9, (a):−1} | + | apply − |
| 5 | …, {():5} | + | |
| end | {():14, (a):−1} | | apply + |

Format: degree 1 first → "-1*a", then "14".

## Edge Case Check
- Everything cancels ("7 - 7") → []. ✅
- Same monomial in different orders ("a * b * c + b * a * c * 4") → one key (a,b,c), coefficient 5. ✅
- Variable given a value → treated as a constant. ✅

## ⚠️ Pitfalls
- **Unsorted monomial keys:** a*b and b*a become different terms.
- **Forgetting zero filtering:** terms like 0*e must not be printed.
- **Wrong sort:** degree descending first, constant last; ties by the variable list, not by coefficient.
- **Tokenizing:** parentheses can touch names and numbers ("(e", "8)"), so scan characters, not split on spaces alone.
- **C++ coefficients:** use `long long` while multiplying.

## 🎯 What the Interviewer Wants
- Reusing a known evaluator and swapping in a richer value type.
- A clean polynomial representation (canonical keys).
- Careful output formatting and ordering.

## Follow-ups
- **Integers only, with parentheses and all four operators:** [LC 0772 Basic Calculator III](../27-0772-basic-calculator-iii/)
- **Only + and − with parentheses:** [LC 0224 Basic Calculator](../26-0224-basic-calculator/)
- **No parentheses, precedence only:** [LC 0227 Basic Calculator II](../19-0227-basic-calculator-ii/)
