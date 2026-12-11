# 06. Linked List

## Core Idea
A linked list gives O(1) insert/delete once you hold the right node, but no random access. Almost every problem is a mix of a few moves: **walk with two pointers** (fast/slow for the middle or cycles, a fixed gap for "n-th from the end"), **rewire `next` pointers** (reverse, splice, cut, reconnect), and **build a new chain behind a dummy node** (merge, partition, filter). Draw the boxes and arrows, save any `next` you're about to overwrite, and use a dummy whenever the head might change.

## When to Use
- "Reverse" all or part of a list, in place (0206, 0092, 0025).
- "Middle", "cycle", "n-th from the end" without knowing the length (0141, 0019, 0143).
- Merge or sort sorted sequences without extra arrays (0021, 0023, 0148).
- Reorder / partition / remove nodes while keeping order (0143, 0086, 0082).
- O(1) "move to front" and "evict oldest" with a hashmap → node index (0146).
- Arrays whose values are valid indices: treat i → nums[i] as a linked list (0287).
- Deep copies of pointer structures: map old node → new node (0138).

## Templates

### Dummy node + tail (build a result chain)
```cpp
ListNode dummy;
ListNode* tail = &dummy;
for (/* each node p to keep */) tail = tail->next = p;
tail->next = nullptr;                    // cut whatever followed
return dummy.next;
```
```python
dummy = tail = ListNode()
for p in nodes_to_keep:
    tail.next = p
    tail = p
tail.next = None
return dummy.next
```
```go
dummy := &ListNode{}
tail := dummy
for _, p := range nodesToKeep {
	tail.Next = p
	tail = p
}
tail.Next = nil
return dummy.Next
```

### Reverse (prev / curr / next)
```cpp
ListNode *prev = nullptr, *curr = head;
while (curr) {
    ListNode* nxt = curr->next;
    curr->next = prev;
    prev = curr;
    curr = nxt;
}
return prev;
```
```python
prev, curr = None, head
while curr:
    curr.next, prev, curr = prev, curr, curr.next
return prev
```
```go
var prev *ListNode
for curr := head; curr != nil; {
	curr.Next, prev, curr = prev, curr, curr.Next
}
return prev
```

### Fast / slow (middle, cycle)
```cpp
ListNode *slow = head, *fast = head;
while (fast && fast->next) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) { /* cycle */ }
}
// no cycle: slow is the middle (second middle for even length)
```
```python
slow = fast = head
while fast and fast.next:
    slow, fast = slow.next, fast.next.next
    if slow is fast:
        ...  # cycle
```
```go
slow, fast := head, head
for fast != nil && fast.Next != nil {
	slow, fast = slow.Next, fast.Next.Next
	if slow == fast {
		// cycle
	}
}
```

## Common Variations
- **Gap of n:** move fast n steps first, then both, to land on the node before the n-th from the end (0019).
- **First vs second middle:** start `fast = head.next` to get the first middle (split for merge sort, 0148); `fast = head` gives the second.
- **Floyd phase 2:** after meeting, restart one pointer at the head; stepping both by 1 meets at the cycle entry (0287).
- **Head insertion:** reverse a sub-range by moving `curr.next` to just after `prev`, `right - left` times (0092).
- **Group reversal:** check k nodes exist, reverse with `prev = groupNext`, reconnect, advance (0025).
- **Two chains, then join:** stable partition (0086), odd/even (0328), split and weave (0143).
- **Ring trick:** connect tail → head, then cut at the new tail (0061).
- **Hashmap + DLL with sentinels:** O(1) reorder and eviction (0146).
- **Old → new map / interleaving** for deep copies (0138).
- **Middle + reverse the back half:** palindrome check in O(1) space, then restore (0234); the middle alone (0876).
- **Floyd phase 2 on a real list:** the cycle entry (0142).
- **Head switching:** walk A then B, and B then A; they meet at the intersection or at null together (0160).
- **Pairwise rewiring with a dummy:** three assignments per pair (0024).
- **Most-significant-digit-first numbers:** stacks to read from the back, prepend the result (0445).
- **Splicing:** insert into a dummy-headed sorted list (0147); splice child lists in place (0430).
- **Sizes first, pointers second:** count the length, give each of k parts `n / k` nodes and the first `n % k` one extra, then cut after each part (0725).
- **Swap values, not nodes:** when only the values must change, find both nodes (k-th from start and end with gap pointers) and swap their values (1721).

## ⚠️ Pitfalls
- **Overwriting `next` before saving it:** the rest of the list is lost.
- **Head changes without a dummy:** removing or reordering the first node needs special cases otherwise.
- **Forgetting to terminate a chain:** a stale `next` creates a cycle (partition, reorder, rotate).
- **Null checks in the right order:** `fast && fast->next` before `fast->next->next`; `curr && curr.val == v`.
- **Comparing values instead of nodes** for cycles, intersections, and copies.
- **Mutating inputs in test drivers:** build a fresh list for each approach.
- **Language notes:** C++ leaks if you don't `delete` removed nodes (fine on LeetCode); Python `a = b = ListNode()` aliases one node; Go `nil` pointer dereference panics.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Pointer rewiring: reverse a list** (Easy): 0206, 0083
2. **Dummy head: merge lists, delete nodes** (Easy): 0021, 0203
3. **Fast/slow pointers: middle and cycle** (Easy): 0876, 0141
4. **Two pointers that switch heads** (Easy): 0160
5. **Combine middle + reverse** (Easy): 0234
6. **Gap pointers and dummy for deletions and swaps** (Medium): 0019, 1721, 0082
7. **Digit lists with carry** (Medium): 0002, 0445
8. **Split into chains or parts, then join** (Medium): 0725, 0328, 0086
9. **Local rewiring: pairs, sublists, rotation** (Medium): 0024, 0092, 0061
10. **Floyd phase 2: cycle entry** (Medium): 0142, 0287
11. **Middle + reverse + merge combined** (Medium): 0143
12. **Sorting a list: insertion then merge sort** (Medium): 0147, 0148
13. **Copy with extra pointers / splice children** (Medium): 0138, 0430
14. **Hashmap + doubly linked list design** (Medium): 0146
15. **Merge k lists with a heap** (Hard): 0023
16. **Reverse in groups of k** (Hard): 0025

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0206 | [Reverse Linked List](01-0206-reverse-linked-list/) | Easy | Iterative reversal | ✅ |
| 1 | 0083 | [Remove Duplicates from Sorted List](02-0083-remove-duplicates-from-sorted-list/) | Easy | Skip equal successors | ✅ |
| 2 | 0021 | [Merge Two Sorted Lists](03-0021-merge-two-sorted-lists/) | Easy | Dummy head merge | ✅ |
| 2 | 0203 | [Remove Linked List Elements](04-0203-remove-linked-list-elements/) | Easy | Dummy head + predecessor pointer | ✅ |
| 3 | 0876 | [Middle of the Linked List](05-0876-middle-of-the-linked-list/) | Easy | Fast/slow pointers | ✅ |
| 3 | 0141 | [Linked List Cycle](06-0141-linked-list-cycle/) | Easy | Floyd fast/slow | ✅ |
| 4 | 0160 | [Intersection of Two Linked Lists](07-0160-intersection-of-two-linked-lists/) | Easy | Two pointers switch heads | ✅ |
| 5 | 0234 | [Palindrome Linked List](08-0234-palindrome-linked-list/) | Easy | Middle + reverse second half | ✅ |
| 6 | 0019 | [Remove Nth Node From End of List](09-0019-remove-nth-node-from-end-of-list/) | Medium | Fast/slow with n gap | ✅ |
| 6 | 1721 | [Swapping Nodes in a Linked List](10-1721-swapping-nodes-in-a-linked-list/) | Medium | Gap pointers for the k-th from the end | ✅ |
| 6 | 0082 | [Remove Duplicates from Sorted List II](11-0082-remove-duplicates-from-sorted-list-ii/) | Medium | Dummy + skip duplicate runs | ✅ |
| 7 | 0002 | [Add Two Numbers](12-0002-add-two-numbers/) | Medium | Digit-wise add with carry | ✅ |
| 7 | 0445 | [Add Two Numbers II](13-0445-add-two-numbers-ii/) | Medium | Two stacks + prepend | ✅ |
| 8 | 0725 | [Split Linked List in Parts](14-0725-split-linked-list-in-parts/) | Medium | Count, then cut n/k (+1 for the first n%k) | ✅ |
| 8 | 0328 | [Odd Even Linked List](15-0328-odd-even-linked-list/) | Medium | Two chains in place, then join | ✅ |
| 8 | 0086 | [Partition List](16-0086-partition-list/) | Medium | Two dummy lists | ✅ |
| 9 | 0024 | [Swap Nodes in Pairs](17-0024-swap-nodes-in-pairs/) | Medium | Dummy + pairwise rewiring | ✅ |
| 9 | 0092 | [Reverse Linked List II](18-0092-reverse-linked-list-ii/) | Medium | Sublist reversal | ✅ |
| 9 | 0061 | [Rotate List](19-0061-rotate-list/) | Medium | Close ring, cut at n-k | ✅ |
| 10 | 0142 | [Linked List Cycle II](20-0142-linked-list-cycle-ii/) | Medium | Floyd phase 2 (cycle entry) | ✅ |
| 10 | 0287 | [Find the Duplicate Number](21-0287-find-the-duplicate-number/) | Medium | Floyd cycle on indices | ✅ |
| 11 | 0143 | [Reorder List](22-0143-reorder-list/) | Medium | Find mid + reverse + merge | ✅ |
| 12 | 0147 | [Insertion Sort List](23-0147-insertion-sort-list/) | Medium | Splice into dummy-headed sorted list | ✅ |
| 12 | 0148 | [Sort List](24-0148-sort-list/) | Medium | Merge sort on list | ✅ |
| 13 | 0138 | [Copy List with Random Pointer](25-0138-copy-list-with-random-pointer/) | Medium | Hashmap old→new / interleave | ✅ |
| 13 | 0430 | [Flatten a Multilevel Doubly Linked List](26-0430-flatten-a-multilevel-doubly-linked-list/) | Medium | Splice child list in place | ✅ |
| 14 | 0146 | [LRU Cache](27-0146-lru-cache/) | Medium | Hashmap + doubly linked list | ✅ |
| 15 | 0023 | [Merge k Sorted Lists](28-0023-merge-k-sorted-lists/) | Hard | Min-heap / divide & conquer | ✅ |
| 16 | 0025 | [Reverse Nodes in k-Group](29-0025-reverse-nodes-in-k-group/) | Hard | Group reversal with dummy | ✅ |
