---
number: 652
title: Find Duplicate Subtrees
difficulty: Medium
topic: Trees
pattern: Postorder subtree signatures in a hashmap (strings or integer IDs)
link: https://leetcode.com/problems/find-duplicate-subtrees/
lists: [Interview Extras]
followup_of: []
related: ["0572 Subtree of Another Tree", "0297 Serialize and Deserialize Binary Tree", "0100 Same Tree"]
---

# 0652. Find Duplicate Subtrees

## ⚡ 30-Second Summary
**Pattern:** Give each subtree a canonical signature, bottom up, and count signatures
**Key insight:** Two subtrees are identical exactly when they have the same value and identical left and right subtrees. So in postorder, a subtree's identity is the triple (left id, value, right id). Map each new triple to a fresh integer ID. Report a node the moment its ID's count reaches 2, so each duplicate shape is reported once.
**Go-to:** Postorder with integer IDs for (left, val, right) triples, O(n) time, O(n) space

## Problem
Return one root node for every subtree shape that appears more than once in the tree. Two subtrees are duplicates if they have the same structure and the same values. [LeetCode](https://leetcode.com/problems/find-duplicate-subtrees/)

**Examples:**
```
Input:  root = [1,2,3,4,null,2,4,null,null,4]
Output: [[2,4],[4]]
Why:    The subtree 2→4 appears twice, and the leaf 4 appears three times.

Input:  root = [2,1,1]
Output: [[1]]
Why:    The two leaves 1 are identical.

Input:  root = [2,2,2,3,null,3,null]
Output: [[2,3],[3]]
Why:    Both children are 2 with a left child 3.
```
(Output shows each duplicate as its level-order serialization, sorted here for stable output.)

**Constraints:**
- 1 ≤ n ≤ 5000; values in [−200, 200].

## Hints
<details><summary>Hint 1</summary>
How could you turn a subtree into a key that two identical subtrees share and no different subtree does?
</details>
<details><summary>Hint 2</summary>
Serialize it with null markers, built from the children's serializations in postorder. Store the counts in a hashmap. What does building those strings cost?
</details>
<details><summary>Hint 3</summary>
Strings make it O(n²). Instead, give each distinct (leftId, val, rightId) triple a small integer ID; the triple is a constant-size key. Add the node to the answer when its ID count becomes exactly 2.
</details>

## Clarifying Questions
- Return each duplicate shape once? (Yes, any one of its roots.)
- Must the structure match exactly, including which side a child is on? (Yes.)
- Any output order? (Yes.)

## Example Walkthrough
`[1,2,3,4,null,2,4,null,null,4]`: the leaf 4 gets ID 1. The left 2 (child 4) is (1, 2, 0) → ID 2. On the right, 3's left subtree is a 2 with child 4: same triple (1, 2, 0) → count 2 → report. The leaf 4 reaches count 2 the second time → report. The third 4 isn't reported again.

## Approaches

### 1. String Serialization per Subtree: O(n²) time, O(n²) space
Postorder builds `val,(left),(right)` strings with "#" for null and counts them in a map. Correct and easy, but each string can be O(n) long.

### 2. Integer IDs for Triples ⭐ Go-to: O(n) time, O(n) space
Postorder; key = (leftId, val, rightId), with ID 0 for null. Each distinct key gets the next integer.
**Why it's the go-to:** constant-size keys make it linear, and it's the same "hash-cons" idea used in compilers.

## Dry Run (Approach 2)
`[2,2,2,3,null,3,null]` (null = ID 0).

| node (postorder) | triple | ID | count | report? |
|------------------|--------|----|-------|---------|
| 3 (left-left) | (0, 3, 0) | 1 | 1 | |
| 2 (left) | (1, 2, 0) | 2 | 1 | |
| 3 (right-left) | (0, 3, 0) | 1 | 2 | **[3]** |
| 2 (right) | (1, 2, 0) | 2 | 2 | **[2,3]** |
| 2 (root) | (2, 2, 2) | 3 | 1 | |

## Edge Case Check
- No duplicates → []. ✅
- Same values but mirrored shape (0 with a left child vs 0 with a right child) → different triples, not duplicates. ✅
- A shape appearing three times → reported once (only when the count hits 2). ✅

## ⚠️ Pitfalls
- **Serializing without null markers:** a node with only a left child and one with only a right child produce the same string.
- **Reporting at count ≥ 2:** gives repeats; report at exactly 2.
- **Ambiguous string keys:** "1,11" vs "11,1" need separators between values.

## 🎯 What the Interviewer Wants
- Postorder signatures and a hashmap.
- The O(n²) cost of strings, and the integer-ID fix.
- Correct handling of structure (null markers) and "report once".

## Follow-ups
- **Is one tree a subtree of another:** [LC 0572 Subtree of Another Tree](../05-0572-subtree-of-another-tree/)
- **Serialization with null markers:** [LC 0297 Serialize and Deserialize Binary Tree](../60-0297-serialize-and-deserialize-binary-tree/)
- **Compare two trees directly:** [LC 0100 Same Tree](../03-0100-same-tree/)
