# 04. Stack

## Core Idea
A stack is LIFO: the last thing pushed is the first thing popped. Reach for it whenever the next decision depends on the **most recent unfinished thing**: the latest open bracket, the latest operand, the latest directory, the outer context before a parenthesis. A special case, the **monotonic stack**, keeps elements in increasing or decreasing order by popping everything the new element "beats"; each pop answers a "next greater/smaller" question for the popped element. Every element is pushed and popped at most once, so a full scan is O(n).

## When to Use
- Matching / nesting: brackets, tags, parentheses with context (0020, 0224).
- Evaluate expressions: postfix directly, infix with a stack of saved context (0150, 0224).
- "Undo the most recent": `..` in paths, backspace in strings (0071).
- "Next greater / next smaller / previous smaller" for every element (0739, 0084).
- Keep an aggregate (like the min) that must survive pops (0155).
- Sort, then merge items into groups from one end (0853).

## Templates

### Matching with a stack
```cpp
vector<char> st;
for (char c : s) {
    if (isOpen(c)) st.push_back(c);
    else if (st.empty() || st.back() != matchOf(c)) return false;
    else st.pop_back();
}
return st.empty();
```
```python
st = []
for c in s:
    if c in OPEN:
        st.append(c)
    elif not st or st.pop() != MATCH[c]:
        return False
return not st
```
```go
st := []byte{}
for i := 0; i < len(s); i++ {
	c := s[i]
	if isOpen(c) {
		st = append(st, c)
	} else if len(st) == 0 || st[len(st)-1] != matchOf(c) {
		return false
	} else {
		st = st[:len(st)-1]
	}
}
return len(st) == 0
```

### Monotonic stack (next greater element)
```cpp
vector<int> ans(n, -1), st;                  // st holds indices, values decreasing
for (int i = 0; i < n; i++) {
    while (!st.empty() && a[i] > a[st.back()]) {
        ans[st.back()] = i;                  // a[i] is the next greater of the popped
        st.pop_back();
    }
    st.push_back(i);
}
```
```python
ans, st = [-1] * n, []
for i, x in enumerate(a):
    while st and x > a[st[-1]]:
        ans[st.pop()] = i
    st.append(i)
```
```go
ans, st := make([]int, n), []int{}
for i := range ans {
	ans[i] = -1
}
for i, x := range a {
	for len(st) > 0 && x > a[st[len(st)-1]] {
		ans[st[len(st)-1]] = i
		st = st[:len(st)-1]
	}
	st = append(st, i)
}
```

### Save context on "(" and restore on ")"
```cpp
if (c == '(') { st.push_back({res, sign}); res = 0; sign = 1; }
else if (c == ')') { auto [r, sg] = st.back(); st.pop_back(); res = r + sg * res; }
```
```python
if c == "(":
    st.append((res, sign)); res, sign = 0, 1
elif c == ")":
    r, sg = st.pop(); res = r + sg * res
```
```go
if c == '(' {
	st = append(st, frame{res, sign})
	res, sign = 0, 1
} else if c == ')' {
	top := st[len(st)-1]
	st = st[:len(st)-1]
	res = top.res + top.sign*res
}
```

## Common Variations
- **Flip the comparison:** `>` gives next greater with a decreasing stack; `<` gives next smaller with an increasing stack (0739, 0084).
- **Answer at pop time vs push time:** at pop time you learn the *next* boundary; the new top after a pop is the *previous* boundary (0084).
- **Sentinel at the end:** push a 0 (or -∞) to flush every remaining element without a cleanup loop (0084).
- **Augment each entry:** store (value, min so far) so aggregates survive pops (0155).
- **Stack of frames:** save (result, sign) or (string, count) per nesting level (0224).
- **Only the top is used:** the stack collapses to a single variable (0853).
- **Backtracking with counts** is a stack in disguise: the call stack holds the open brackets (0022).
- **Circular arrays:** loop 2n times with `i % n`, push only in the first pass (0503).
- **Contribution counting:** each element is the min of (left choices) × (right choices) subarrays; strict on one side, non-strict on the other (0907).
- **Greedy smallest sequence:** pop bigger tops while removals remain (0402) or while the top recurs later (0316).
- **Expression evaluation:** remember the previous operator; * and / act on the top; recurse on '(' (0227, 0772).
- **Index stack with a base marker:** the bottom index marks where the current valid run starts (0032).
- **Unmatched brackets:** stack of '(' indices plus marks for stray ')' (1249); one bracket type collapses to a counter (0921).
- **2-D to 1-D:** per-row histograms reduce Maximal Rectangle to 0084 (0085).
- **Two stacks make a queue:** pour the inbox into the outbox only when the outbox is empty; each element moves once, so amortized O(1) (0232).
- **Lazy iterator over nested data:** a stack of (container, index) frames replaces recursion; do the descending in hasNext so empty sub-lists are skipped (0341).
- **Keep exactly k (not remove k):** pop only while `stack size − 1 + elements left ≥ k` (1673); two arrays → try every split and merge by comparing remaining suffixes (0321).

## ⚠️ Pitfalls
- **Reading the top of an empty stack:** always check empty first (`st.back()` on empty is UB in C++, a panic in Go).
- **Storing values when you need distances:** push indices and read values through them.
- **Strict vs non-strict comparison:** decide how equal elements behave (0739 needs strictly warmer).
- **Forgetting leftovers:** elements still on the stack at the end need a default answer (0, -1) or a final flush.
- **C++ `std::stack::pop()` returns void:** read `top()` first. `vector` as a stack is usually simpler.
- **Python `list.pop(0)`** is O(n): that's a queue, use `collections.deque`.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Push opens, pop on matching close** (Easy): 0020
2. **Two stacks reverse order: a queue from stacks** (Easy): 0232
3. **First monotonic stack: next greater element** (Easy): 0496
4. **Parentheses balance: counters, then an index stack** (Medium): 0921, 1541, 1249
5. **Augment the stack with extra state** (Medium): 0155, 0150
6. **Stack as a path/token processor** (Medium): 0071
7. **Explicit stack of frames replaces recursion** (Medium): 0341
8. **Monotonic stack: wait for a bigger value** (Medium): 0739, 0503, 0901
9. **Greedy pops for the smallest result** (Medium): 0402, 1673, 0316
10. **Sort first, then stack collapses fleets** (Medium): 0853
11. **Generate valid strings by open/close counts** (Medium): 0022
12. **Operator precedence without parentheses** (Medium): 0227
13. **Contribution counting via previous/next smaller** (Medium): 0907, 2104
14. **Stack of indices with a base marker** (Hard): 0032
15. **Largest rectangle: pop computes width** (Hard): 0084
16. **Reduce 2-D to histogram per row** (Hard): 0085
17. **Greedy stack per array, then suffix merge** (Hard): 0321
18. **Parentheses and signs in an expression** (Hard): 0224, 0772
19. **Same evaluator with polynomial values** (Hard): 0770

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0020 | [Valid Parentheses](01-0020-valid-parentheses/) | Easy | Stack matching | ✅ |
| 2 | 0232 | [Implement Queue using Stacks](02-0232-implement-queue-using-stacks/) | Easy | Inbox/outbox stacks, amortized O(1) | ✅ |
| 3 | 0496 | [Next Greater Element I](03-0496-next-greater-element-i/) | Easy | Monotonic stack + map | ✅ |
| 4 | 0921 | [Minimum Add to Make Parentheses Valid](04-0921-minimum-add-to-make-parentheses-valid/) | Medium | Balance counter | ✅ |
| 4 | 1541 | [Minimum Insertions to Balance a Parentheses String](05-1541-minimum-insertions-to-balance-a-parentheses-string/) | Medium | Owed-')' counter, odd-need fix | ✅ |
| 4 | 1249 | [Minimum Remove to Make Valid Parentheses](06-1249-minimum-remove-to-make-valid-parentheses/) | Medium | Stack of unmatched indices | ✅ |
| 5 | 0155 | [Min Stack](07-0155-min-stack/) | Medium | Stack of (val, min) | ✅ |
| 5 | 0150 | [Evaluate Reverse Polish Notation](08-0150-evaluate-reverse-polish-notation/) | Medium | Operand stack | ✅ |
| 6 | 0071 | [Simplify Path](09-0071-simplify-path/) | Medium | Stack of directory names | ✅ |
| 7 | 0341 | [Flatten Nested List Iterator](10-0341-flatten-nested-list-iterator/) | Medium | Lazy stack of (list, index) | ✅ |
| 8 | 0739 | [Daily Temperatures](11-0739-daily-temperatures/) | Medium | Monotonic decreasing stack | ✅ |
| 8 | 0503 | [Next Greater Element II](12-0503-next-greater-element-ii/) | Medium | Monotonic stack, two passes (circular) | ✅ |
| 8 | 0901 | [Online Stock Span](13-0901-online-stock-span/) | Medium | Monotonic stack with spans | ✅ |
| 9 | 0402 | [Remove K Digits](14-0402-remove-k-digits/) | Medium | Monotonic increasing stack | ✅ |
| 9 | 1673 | [Find the Most Competitive Subsequence](15-1673-find-the-most-competitive-subsequence/) | Medium | Monotonic stack + keep-k guard | ✅ |
| 9 | 0316 | [Remove Duplicate Letters](16-0316-remove-duplicate-letters/) | Medium | Monotonic stack + last occurrence | ✅ |
| 10 | 0853 | [Car Fleet](17-0853-car-fleet/) | Medium | Sort by position + stack of arrival times | ✅ |
| 11 | 0022 | [Generate Parentheses](18-0022-generate-parentheses/) | Medium | Backtracking on open/close counts | ✅ |
| 12 | 0227 | [Basic Calculator II](19-0227-basic-calculator-ii/) | Medium | Stack of terms, apply * / immediately | ✅ |
| 13 | 0907 | [Sum of Subarray Minimums](20-0907-sum-of-subarray-minimums/) | Medium | Monotonic stack, contribution counting | ✅ |
| 13 | 2104 | [Sum of Subarray Ranges](21-2104-sum-of-subarray-ranges/) | Medium | Contribution: sum of max − sum of min | ✅ |
| 14 | 0032 | [Longest Valid Parentheses](22-0032-longest-valid-parentheses/) | Hard | Stack of indices with base | ✅ |
| 15 | 0084 | [Largest Rectangle in Histogram](23-0084-largest-rectangle-in-histogram/) | Hard | Monotonic increasing stack | ✅ |
| 16 | 0085 | [Maximal Rectangle](24-0085-maximal-rectangle/) | Hard | Histogram per row + largest rectangle | ✅ |
| 17 | 0321 | [Create Maximum Number](25-0321-create-maximum-number/) | Hard | Split k, max subsequence per array, suffix merge | ✅ |
| 18 | 0224 | [Basic Calculator](26-0224-basic-calculator/) | Hard | Stack for sign/paren context | ✅ |
| 18 | 0772 | [Basic Calculator III](27-0772-basic-calculator-iii/) | Hard | Recursive previous-operator stack | ✅ |
| 19 | 0770 | [Basic Calculator IV](28-0770-basic-calculator-iv/) | Hard | Two-stack evaluator with polynomial values | ✅ |
