# 07. Trees

## Core Idea
Almost every binary-tree problem is a traversal plus a decision about **what flows down** (parameters: depth, path max, remaining sum, allowed range) and **what flows up** (return values: height, gain, "found p or q"). DFS (recursion or a stack) handles path and subtree questions; BFS (a queue, one level at a time) handles level questions. For a BST, **inorder is sorted**, and the ordering lets you discard a whole subtree at each step (O(h) instead of O(n)).

## When to Use
- Height / depth / balance / diameter: DFS returning a value up (0104, 0110, 0543).
- Best path anywhere in the tree: return a one-sided value, record the bent path in a global (0543, 0124).
- Level by level, right side view, averages, zigzag: BFS with a level-size snapshot (0102, 0199, 0637, 0103).
- Root-to-node conditions: pass state down (0112, 0129, 1448, 0098).
- BST sorted order, k-th smallest, closest values: inorder (0230, 0530, 0173).
- BST search / LCA: walk down using the ordering (0235).
- Rebuild or encode trees: traversals + index maps, or null markers (0105, 0106, 0297).
- Compare structures: parallel DFS on two trees (0100, 0101, 0572).

## Templates

### DFS returning a value (height) + global answer
```cpp
int best = 0;
int dfs(TreeNode* n) {
    if (!n) return 0;
    int L = dfs(n->left), R = dfs(n->right);
    best = max(best, L + R);             // answer that "bends" at n
    return 1 + max(L, R);                // what the parent can use
}
```
```python
best = 0
def dfs(n):
    nonlocal best
    if not n:
        return 0
    L, R = dfs(n.left), dfs(n.right)
    best = max(best, L + R)
    return 1 + max(L, R)
```
```go
best := 0
var dfs func(n *TreeNode) int
dfs = func(n *TreeNode) int {
	if n == nil {
		return 0
	}
	L, R := dfs(n.Left), dfs(n.Right)
	best = max(best, L+R)
	return 1 + max(L, R)
}
```

### BFS by level
```cpp
queue<TreeNode*> q;
if (root) q.push(root);
while (!q.empty()) {
    for (int sz = q.size(); sz > 0; sz--) {   // exactly one level
        TreeNode* n = q.front(); q.pop();
        // process n
        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
    }
}
```
```python
q = deque([root] if root else [])
while q:
    for _ in range(len(q)):
        n = q.popleft()
        # process n
        if n.left: q.append(n.left)
        if n.right: q.append(n.right)
```
```go
q := []*TreeNode{}
if root != nil {
	q = append(q, root)
}
for len(q) > 0 {
	for sz := len(q); sz > 0; sz-- {
		n := q[0]
		q = q[1:]
		// process n
		if n.Left != nil {
			q = append(q, n.Left)
		}
		if n.Right != nil {
			q = append(q, n.Right)
		}
	}
}
```

### Iterative inorder (BST in sorted order)
```cpp
vector<TreeNode*> st;
for (TreeNode* cur = root; cur || !st.empty();) {
    while (cur) { st.push_back(cur); cur = cur->left; }
    cur = st.back(); st.pop_back();
    // visit cur (ascending order)
    cur = cur->right;
}
```
```python
st, cur = [], root
while cur or st:
    while cur:
        st.append(cur); cur = cur.left
    cur = st.pop()
    # visit cur
    cur = cur.right
```
```go
st := []*TreeNode{}
for cur := root; cur != nil || len(st) > 0; {
	for ; cur != nil; cur = cur.Left {
		st = append(st, cur)
	}
	cur = st[len(st)-1]
	st = st[:len(st)-1]
	// visit cur
	cur = cur.Right
}
```

## Common Variations
- **State passed down:** remaining sum (0112), number so far (0129), path max (1448), (lo, hi) bounds (0098).
- **Sentinel return values:** -1 for "unbalanced" (0110); null / node for "found" (0236).
- **Clamp negatives:** max(0, gain) when a branch can be skipped (0124).
- **Mirror recursion:** cross left/right arguments (0101).
- **Rebuild from traversals:** preorder/postorder give roots, inorder gives the split; a value→index map makes it O(n) (0105, 0106).
- **Null markers make one traversal enough** to serialize (0297, 0572).
- **O(1)-space tricks:** splice via the rightmost node of the left subtree (0114), walk levels through `next` (0117).
- **Use the shape:** perfect subtrees have 2^h - 1 nodes (0222); middle of a sorted array → balanced BST (0108).
- **Backtracking paths:** push, recurse, pop; copy the path only at a leaf (0113, 0257).
- **Prefix sums on a root path:** count[cur − target], then undo the count on the way back (0437).
- **Treat the tree as a graph:** a parent map plus BFS for distance-k (0863); parent pointers turn LCA into list intersection (1650).
- **Heap indices per level:** 2i / 2i+1, normalised by the level's first index (0662); "no node after a null" for completeness (0958).
- **Return pairs from postorder:** (height, lca) (1123); one-sided arms through equal values (0687).
- **Inorder rebuilds:** relink onto a tail (0897), rebuild balanced from the middle (1382, 0109), neighbour gaps (0783).
- **Serialize subtrees** into IDs to find duplicates (0652); a BST needs only preorder + bounds (0449).
- **Pre + post order:** the left child's position in postorder gives the split; not unique (0889).
- **Inorder without recursion:** explicit stack of the left spine, or Morris threading for O(1) space (0094); the same walk with a prev pointer repairs two swapped BST values (0099).
- **Two run lengths per node:** return (inc, dec) and join them through the node, like diameter (0549).
- **Columns top-to-bottom:** BFS carrying a column index gives row order inside each column without sorting (0314).

## ⚠️ Pitfalls
- **Null checks first:** check `node` before `node.val`; check both nulls before comparing two trees.
- **Leaf vs null:** path problems end at leaves (no children), not at null children.
- **Local vs global BST checks:** compare against the whole allowed range, not just the parent (0098).
- **Sentinels at the int limits:** values can be INT_MIN / INT_MAX; use 64-bit or nullable bounds.
- **Python recursion limit (~1000):** deep skewed trees need BFS / an explicit stack or `sys.setrecursionlimit`.
- **Level size snapshot:** read the queue size before pushing children.
- **Build order with a shared index:** preorder builds left first, postorder (read backwards) builds right first.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Basic recursion: compute and transform a tree** (Easy): 0104, 0226
2. **Compare two trees with parallel DFS** (Easy): 0100, 0101, 0572
3. **BFS level by level** (Easy): 0111, 0637
4. **Root-to-leaf DFS carrying path state** (Easy): 0112, 1022, 0257
5. **Height DFS returning extra info / global best** (Easy): 0110, 0543
6. **Build a balanced BST from sorted input** (Easy): 0108
7. **Inorder three ways: recursion, stack, Morris** (Easy): 0094
8. **BST inorder, compare with previous node** (Easy): 0530, 0783, 0897
9. **Two Sum on a BST: set or sorted inorder** (Easy): 0653
10. **Complete-tree height trick** (Easy): 0222
11. **Level-order traversal variations** (Medium): 0102, 0199, 0515, 0107
12. **Level traversal with direction and next pointers** (Medium): 0103, 0116, 0117
13. **BFS with null checks and position indices** (Medium): 0958, 0662
14. **Vertical order: BFS carrying a column index** (Medium): 0314
15. **Top-down DFS carrying path state** (Medium): 1448, 0129, 0113
16. **Paths starting anywhere: run length, prefix sums** (Medium): 0298, 0437
17. **BST validation and inorder order** (Medium): 0098, 0230, 0173, 0099
18. **BST insert, then rebuild from preorder** (Medium): 0701, 1008
19. **BST operations: LCA, delete, serialize** (Medium): 0235, 0450, 0449
20. **Lowest common ancestor in general trees** (Medium): 0236, 1650, 1123, 0865
21. **Path through a node, update a global** (Medium): 0687, 0549
22. **Tree as graph: parent map plus BFS** (Medium): 0863
23. **Construct a tree from traversals** (Medium): 0105, 0106, 0889
24. **Build balanced trees from inorder or a list** (Medium): 1382, 0109
25. **Rewire a tree in place** (Medium): 0114
26. **Divide and conquer on a grid** (Medium): 0427
27. **Serialize subtrees to find duplicates** (Medium): 0652
28. **Max path sum with gain and global** (Hard): 0124
29. **Serialize and deserialize any tree** (Hard): 0297
30. **Vertical order with coordinates and sorting** (Hard): 0987

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0104 | [Maximum Depth of Binary Tree](01-0104-maximum-depth-of-binary-tree/) | Easy | DFS height | ✅ |
| 1 | 0226 | [Invert Binary Tree](02-0226-invert-binary-tree/) | Easy | DFS swap children | ✅ |
| 2 | 0100 | [Same Tree](03-0100-same-tree/) | Easy | Parallel DFS | ✅ |
| 2 | 0101 | [Symmetric Tree](04-0101-symmetric-tree/) | Easy | Mirror DFS | ✅ |
| 2 | 0572 | [Subtree of Another Tree](05-0572-subtree-of-another-tree/) | Easy | DFS + same-tree check | ✅ |
| 3 | 0111 | [Minimum Depth of Binary Tree](06-0111-minimum-depth-of-binary-tree/) | Easy | BFS, first leaf | ✅ |
| 3 | 0637 | [Average of Levels in Binary Tree](07-0637-average-of-levels-in-binary-tree/) | Easy | BFS by level | ✅ |
| 4 | 0112 | [Path Sum](08-0112-path-sum/) | Easy | DFS with remaining sum | ✅ |
| 4 | 1022 | [Sum of Root To Leaf Binary Numbers](09-1022-sum-of-root-to-leaf-binary-numbers/) | Easy | DFS carrying the number | ✅ |
| 4 | 0257 | [Binary Tree Paths](10-0257-binary-tree-paths/) | Easy | Backtracking path DFS | ✅ |
| 5 | 0110 | [Balanced Binary Tree](11-0110-balanced-binary-tree/) | Easy | DFS height with early exit | ✅ |
| 5 | 0543 | [Diameter of Binary Tree](12-0543-diameter-of-binary-tree/) | Easy | DFS height, update global | ✅ |
| 6 | 0108 | [Convert Sorted Array to Binary Search Tree](13-0108-convert-sorted-array-to-binary-search-tree/) | Easy | Divide at middle | ✅ |
| 7 | 0094 | [Binary Tree Inorder Traversal](14-0094-binary-tree-inorder-traversal/) | Easy | Inorder: recursion, stack, Morris | ✅ |
| 8 | 0530 | [Minimum Absolute Difference in BST](15-0530-minimum-absolute-difference-in-bst/) | Easy | Inorder, track prev | ✅ |
| 8 | 0783 | [Minimum Distance Between BST Nodes](16-0783-minimum-distance-between-bst-nodes/) | Easy | Inorder, track prev | ✅ |
| 8 | 0897 | [Increasing Order Search Tree](17-0897-increasing-order-search-tree/) | Easy | Inorder relink with tail | ✅ |
| 9 | 0653 | [Two Sum IV - Input is a BST](18-0653-two-sum-iv-input-is-a-bst/) | Easy | DFS + hash set / inorder + two pointers | ✅ |
| 10 | 0222 | [Count Complete Tree Nodes](19-0222-count-complete-tree-nodes/) | Easy | Compare left/right heights | ✅ |
| 11 | 0102 | [Binary Tree Level Order Traversal](20-0102-binary-tree-level-order-traversal/) | Medium | BFS by level | ✅ |
| 11 | 0199 | [Binary Tree Right Side View](21-0199-binary-tree-right-side-view/) | Medium | BFS, last per level | ✅ |
| 11 | 0515 | [Find Largest Value in Each Tree Row](22-0515-find-largest-value-in-each-tree-row/) | Medium | BFS by level, max | ✅ |
| 11 | 0107 | [Binary Tree Level Order Traversal II](23-0107-binary-tree-level-order-traversal-ii/) | Medium | BFS by level + reverse | ✅ |
| 12 | 0103 | [Binary Tree Zigzag Level Order Traversal](24-0103-binary-tree-zigzag-level-order-traversal/) | Medium | BFS, alternate direction | ✅ |
| 12 | 0116 | [Populating Next Right Pointers in Each Node](25-0116-populating-next-right-pointers-in-each-node/) | Medium | Walk levels via next | ✅ |
| 12 | 0117 | [Populating Next Right Pointers in Each Node II](26-0117-populating-next-right-pointers-in-each-node-ii/) | Medium | Level linking with dummy | ✅ |
| 13 | 0958 | [Check Completeness of a Binary Tree](27-0958-check-completeness-of-a-binary-tree/) | Medium | BFS, no node after null | ✅ |
| 13 | 0662 | [Maximum Width of Binary Tree](28-0662-maximum-width-of-binary-tree/) | Medium | BFS with heap indices | ✅ |
| 14 | 0314 | [Binary Tree Vertical Order Traversal](29-0314-binary-tree-vertical-order-traversal/) | Medium | BFS with column index | ✅ |
| 15 | 1448 | [Count Good Nodes in Binary Tree](30-1448-count-good-nodes-in-binary-tree/) | Medium | DFS with path max | ✅ |
| 15 | 0129 | [Sum Root to Leaf Numbers](31-0129-sum-root-to-leaf-numbers/) | Medium | DFS carrying the number | ✅ |
| 15 | 0113 | [Path Sum II](32-0113-path-sum-ii/) | Medium | Backtracking path DFS | ✅ |
| 16 | 0298 | [Binary Tree Longest Consecutive Sequence](33-0298-binary-tree-longest-consecutive-sequence/) | Medium | Top-down run length | ✅ |
| 16 | 0437 | [Path Sum III](34-0437-path-sum-iii/) | Medium | Prefix sum hashmap on path | ✅ |
| 17 | 0098 | [Validate Binary Search Tree](35-0098-validate-binary-search-tree/) | Medium | DFS with bounds | ✅ |
| 17 | 0230 | [Kth Smallest Element in a BST](36-0230-kth-smallest-element-in-a-bst/) | Medium | Inorder traversal | ✅ |
| 17 | 0173 | [Binary Search Tree Iterator](37-0173-binary-search-tree-iterator/) | Medium | Controlled inorder with stack | ✅ |
| 17 | 0099 | [Recover Binary Search Tree](38-0099-recover-binary-search-tree/) | Medium | Inorder with prev, find the swapped pair | ✅ |
| 18 | 0701 | [Insert into a Binary Search Tree](39-0701-insert-into-a-binary-search-tree/) | Medium | BST descent, attach at null child | ✅ |
| 18 | 1008 | [Construct Binary Search Tree from Preorder Traversal](40-1008-construct-binary-search-tree-from-preorder-traversal/) | Medium | Preorder + upper bound, shared index | ✅ |
| 19 | 0235 | [Lowest Common Ancestor of a Binary Search Tree](41-0235-lowest-common-ancestor-of-a-binary-search-tree/) | Medium | BST split point | ✅ |
| 19 | 0450 | [Delete Node in a BST](42-0450-delete-node-in-a-bst/) | Medium | BST delete via successor | ✅ |
| 19 | 0449 | [Serialize and Deserialize BST](43-0449-serialize-and-deserialize-bst/) | Medium | Preorder + BST bounds | ✅ |
| 20 | 0236 | [Lowest Common Ancestor of a Binary Tree](44-0236-lowest-common-ancestor-of-a-binary-tree/) | Medium | Postorder DFS | ✅ |
| 20 | 1650 | [Lowest Common Ancestor of a Binary Tree III](45-1650-lowest-common-ancestor-of-a-binary-tree-iii/) | Medium | Two-pointer switch on parents | ✅ |
| 20 | 1123 | [Lowest Common Ancestor of Deepest Leaves](46-1123-lowest-common-ancestor-of-deepest-leaves/) | Medium | Postorder (height, lca) | ✅ |
| 20 | 0865 | [Smallest Subtree with all the Deepest Nodes](47-0865-smallest-subtree-with-all-the-deepest-nodes/) | Medium | Postorder returning (height, node) | ✅ |
| 21 | 0687 | [Longest Univalue Path](48-0687-longest-univalue-path/) | Medium | DFS arms, update global | ✅ |
| 21 | 0549 | [Binary Tree Longest Consecutive Sequence II](49-0549-binary-tree-longest-consecutive-sequence-ii/) | Medium | Postorder returning (inc, dec) | ✅ |
| 22 | 0863 | [All Nodes Distance K in Binary Tree](50-0863-all-nodes-distance-k-in-binary-tree/) | Medium | Parent map + BFS | ✅ |
| 23 | 0105 | [Construct Binary Tree from Preorder and Inorder Traversal](51-0105-construct-binary-tree-from-preorder-and-inorder-traversal/) | Medium | Recursion + inorder index map | ✅ |
| 23 | 0106 | [Construct Binary Tree from Inorder and Postorder Traversal](52-0106-construct-binary-tree-from-inorder-and-postorder-traversal/) | Medium | Recursion + inorder index map | ✅ |
| 23 | 0889 | [Construct Binary Tree from Preorder and Postorder Traversal](53-0889-construct-binary-tree-from-preorder-and-postorder-traversal/) | Medium | Recursion + postorder index map | ✅ |
| 24 | 1382 | [Balance a Binary Search Tree](54-1382-balance-a-binary-search-tree/) | Medium | Inorder + build from middle | ✅ |
| 24 | 0109 | [Convert Sorted List to Binary Search Tree](55-0109-convert-sorted-list-to-binary-search-tree/) | Medium | Inorder simulation on list | ✅ |
| 25 | 0114 | [Flatten Binary Tree to Linked List](56-0114-flatten-binary-tree-to-linked-list/) | Medium | Reverse preorder / Morris | ✅ |
| 26 | 0427 | [Construct Quad Tree](57-0427-construct-quad-tree/) | Medium | Divide & conquer on grid | ✅ |
| 27 | 0652 | [Find Duplicate Subtrees](58-0652-find-duplicate-subtrees/) | Medium | Subtree IDs in hashmap | ✅ |
| 28 | 0124 | [Binary Tree Maximum Path Sum](59-0124-binary-tree-maximum-path-sum/) | Hard | DFS gain, update global | ✅ |
| 29 | 0297 | [Serialize and Deserialize Binary Tree](60-0297-serialize-and-deserialize-binary-tree/) | Hard | Preorder with null markers | ✅ |
| 30 | 0987 | [Vertical Order Traversal of a Binary Tree](61-0987-vertical-order-traversal-of-a-binary-tree/) | Hard | DFS (col,row,val) + sort | ✅ |
