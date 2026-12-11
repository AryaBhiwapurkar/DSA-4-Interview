# 08. Tries

## Core Idea
A trie (prefix tree) stores strings character by character: each node has one child per possible next character and a flag (or the word itself) marking "a word ends here". Words that share a prefix share a path, so "does any word start with P?" costs O(|P|), independent of how many words are stored. Tries shine when you ask many prefix questions, or walk many words at once (a grid DFS that stops the moment its path leaves the trie).

## When to Use
- Prefix queries: startsWith, autocomplete, counting words with a prefix (0208).
- Exact search with wildcards: branch only at the wildcard (0211).
- Searching many words simultaneously in a grid or text: trie + DFS with pruning (0212).
- Longest common prefix of many strings, word-break style dictionaries, XOR-maximum with a bitwise trie.

## Templates

### Node, insert, search, startsWith
```cpp
struct Node { Node* next[26] = {}; bool isEnd = false; };
void insert(Node* root, const string& w) {
    Node* n = root;
    for (char c : w) {
        if (!n->next[c - 'a']) n->next[c - 'a'] = new Node();
        n = n->next[c - 'a'];
    }
    n->isEnd = true;
}
Node* walk(Node* n, const string& s) {
    for (char c : s) if (!(n = n->next[c - 'a'])) return nullptr;
    return n;                            // search: walk && isEnd; startsWith: walk != null
}
```
```python
class Node:
    def __init__(self):
        self.next = {}          # or [None] * 26
        self.is_end = False

def insert(root, w):
    n = root
    for c in w:
        n = n.next.setdefault(c, Node())
    n.is_end = True

def walk(n, s):
    for c in s:
        n = n.next.get(c)
        if not n:
            return None
    return n
```
```go
type node struct {
	next  [26]*node
	isEnd bool
}

func insert(root *node, w string) {
	n := root
	for i := 0; i < len(w); i++ {
		c := w[i] - 'a'
		if n.next[c] == nil {
			n.next[c] = &node{}
		}
		n = n.next[c]
	}
	n.isEnd = true
}
```

### Wildcard DFS
```python
def dfs(n, i):
    if i == len(p):
        return n.is_end
    if p[i] != ".":
        c = n.next.get(p[i])
        return c is not None and dfs(c, i + 1)
    return any(dfs(c, i + 1) for c in n.next.values())
```

## Common Variations
- **Children as array vs hashmap:** array[26] is fast and simple; a map saves memory for large alphabets.
- **Store the word at the end node** instead of a flag, so a DFS can report it without rebuilding strings (0212).
- **Prefix counts per node** for "how many words start with P".
- **Pruning:** delete branches whose words were all found (0212).
- **Bitwise trie:** 0/1 children over bits for maximum XOR pair problems; walk greedily toward the opposite bit from the top (0421).
- **Shortest-prefix lookup:** stop at the first end-of-word mark while walking a word (0648).
- **Cache answers in nodes:** keep the top-3 words per node for autocomplete; or skip the trie and binary search a sorted list (1268).
- **Queries with a limit on allowed values:** sort queries by the limit and insert values into the trie as the limit grows (offline), or store the minimum value per node (1707).
- **Stateful typing:** keep a cursor node that advances one edge per keystroke and goes dead when no child exists (0642).

## ⚠️ Pitfalls
- **search vs startsWith:** search must check the end flag; a path alone only proves a prefix.
- **Duplicates in grid search:** clear a word once found.
- **Memory:** 26 pointers per node add up; consider maps or a node pool for huge inputs.
- **Visited marking in grid DFS:** mark before recursing, restore after.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Build the basic trie: insert, search, prefix** (Medium): 0208
2. **Walk the trie to the shortest prefix** (Medium): 0648, 1268
3. **DFS through the trie for wildcards** (Medium): 0211
4. **Binary trie, greedy on opposite bits** (Medium): 0421
5. **Trie with per-node counts and a typing cursor** (Hard): 0642
6. **Binary trie with queries sorted offline** (Hard): 1707
7. **Trie-guided grid backtracking with pruning** (Hard): 0212

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0208 | [Implement Trie (Prefix Tree)](01-0208-implement-trie-prefix-tree/) | Medium | Trie | ✅ |
| 2 | 0648 | [Replace Words](02-0648-replace-words/) | Medium | Trie shortest-prefix lookup | ✅ |
| 2 | 1268 | [Search Suggestions System](03-1268-search-suggestions-system/) | Medium | Sort + binary search / trie top-3 | ✅ |
| 3 | 0211 | [Design Add and Search Words Data Structure](04-0211-design-add-and-search-words-data-structure/) | Medium | Trie + DFS on wildcard | ✅ |
| 4 | 0421 | [Maximum XOR of Two Numbers in an Array](05-0421-maximum-xor-of-two-numbers-in-an-array/) | Medium | Binary trie, greedy opposite bit | ✅ |
| 5 | 0642 | [Design Search Autocomplete System](06-0642-design-search-autocomplete-system/) | Hard | Trie with per-node counts + typing cursor | ✅ |
| 6 | 1707 | [Maximum XOR With an Element From Array](07-1707-maximum-xor-with-an-element-from-array/) | Hard | Offline queries by limit + binary trie | ✅ |
| 7 | 0212 | [Word Search II](08-0212-word-search-ii/) | Hard | Trie + grid backtracking | ✅ |
