---
number: 341
title: Flatten Nested List Iterator
difficulty: Medium
topic: Stack
pattern: Lazy iterator with a stack of (list, index) frames
link: https://leetcode.com/problems/flatten-nested-list-iterator/
lists: [Interview Extras]
followup_of: ["0173 Binary Search Tree Iterator"]
related: ["0173 Binary Search Tree Iterator", "0251 Flatten 2D Vector", "0284 Peeking Iterator"]
---

# 0341. Flatten Nested List Iterator

## ⚡ 30-Second Summary
**Pattern:** Explicit stack replacing recursion, advanced lazily
**Key insight:** A recursive flatten keeps "where am I in each list" on the call stack. Keep those frames yourself: a stack of (list, index). `hasNext()` does all the work: it pops finished lists and descends into sub-lists until the top frame points at an integer (or the stack is empty). This also skips empty lists like `[[]]` correctly.
**Go-to:** Stack of (list, index), O(1) amortized per call, O(depth) space

## Problem
Given a nested list of integers (each element is an integer or a list), implement an iterator with `next()` and `hasNext()` that yields the integers in flattened left-to-right order. [LeetCode](https://leetcode.com/problems/flatten-nested-list-iterator/)

**Examples:**
```
Input:  nestedList = [[1,1],2,[1,1]]
Output: [1,1,2,1,1]
Why:    Read left to right, opening each inner list in place.

Input:  nestedList = [1,[4,[6]]]
Output: [1,4,6]
Why:    1, then inside [4,[6]]: 4, then inside [6]: 6.
```

**Constraints:**
- Up to 500 elements; integers fit in 32 bits.
- The driver calls `hasNext()` before each `next()`, but a robust `next()` shouldn't rely on it.

## Hints
<details><summary>Hint 1</summary>
Flattening everything in the constructor works. What would a lazy version need to remember between calls?
</details>
<details><summary>Hint 2</summary>
For each list you are inside, the position you're at. That's exactly what recursion keeps on its call stack.
</details>
<details><summary>Hint 3</summary>
Stack of (list, index). In hasNext: while the stack isn't empty, pop exhausted frames; if the current element is a list, advance the index and push (that list, 0); if it's an integer, return true. next() calls hasNext() and returns that integer, advancing the index.
</details>

## Clarifying Questions
- Can lists be empty, or contain only empty lists? (Yes: `[[],[[]]]` yields nothing.)
- Will next() be called without hasNext()? (The driver doesn't, but next() can call hasNext() itself.)
- Is the input modified while iterating? (No.)

## Example Walkthrough
[1,[4,[6]]]: stack [(L,0)]. hasNext: L[0] = 1 is an integer → true; next → 1.
hasNext: L[1] is a list → index to 2, push ([4,[6]],0) → 4 is an integer; next → 4.
hasNext: [4,[6]][1] is a list → push ([6],0) → 6; next → 6.
hasNext: pop [6], pop [4,[6]], pop L → false.

## Approaches

### 1. Flatten Up Front: O(N) constructor, O(1) next/hasNext, O(N) space
Recursively collect every integer into an array in the constructor; iterate with an index.

### 2. Lazy Stack of (List, Index) ⭐ Go-to: O(1) amortized per call, O(depth) space
As in the hints.
**Why it's the go-to:** it's what "iterator" usually implies: no full copy, works on huge or streamed inputs, and handles empty lists naturally.

## Dry Run (Approach 2)
nestedList = [[],[[]],3] (empty lists to skip).

| call | stack before (top last) | action | returns |
|------|-------------------------|--------|---------|
| hasNext | (L,0) | L[0] = [] is a list → (L,1), push ([],0) | |
| | (L,1) ([],0) | [] exhausted → pop | |
| | (L,1) | L[1] = [[]] → (L,2), push ([[]],0) | |
| | (L,2) ([[]],0) | [] inside → ([[]],1), push ([],0) → pop, pop | |
| | (L,2) | L[2] = 3 is an integer | true |
| next | (L,2) | return 3, (L,3) | 3 |
| hasNext | (L,3) | L exhausted → pop; stack empty | false |

## Edge Case Check
- Empty outer list → hasNext false immediately. ✅
- Only empty lists → false. ✅
- Deep nesting ([[[[5]]]]) → stack depth 5, one integer. ✅

## ⚠️ Pitfalls
- **Checking only "stack not empty" in hasNext:** a frame may point at an empty list, which yields nothing.
- **Doing the descent in next() only:** then hasNext() can return true when only empty lists remain.
- **C++ iterator lifetime:** frames keep iterators into the caller's vectors; take `getList()` by reference, never a temporary copy.

## 🎯 What the Interviewer Wants
- Recursion → explicit stack conversion.
- Laziness: the work happens in hasNext, amortized O(1).
- Correct handling of empty sub-lists.

## Follow-ups
- **Same lazy-stack idea on a tree:** [LC 0173 Binary Search Tree Iterator](../../07-trees/37-0173-binary-search-tree-iterator/)
- **Only two levels (2-D vector):** LC 0251 Flatten 2D Vector (not added yet)
- **Add peek() to any iterator:** LC 0284 Peeking Iterator (not added yet)
