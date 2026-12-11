# 14. 2-D Dynamic Programming

## Core Idea
Same recipe as 1-D DP, but the state needs two numbers: a grid cell (r, c), two prefix lengths (i, j), an interval (l, r), or a position plus a small mode (day, holding / transactions left). Write the state as a sentence ("dp[i][j] = answer for a[:i] and b[:j]"), take the recurrence from the **last** decision, and fix the empty-prefix / first-row base cases. Most 2-D tables only read the previous row, so they roll down to O(n) space; the loop direction (forward or backward) decides whether a value is "this row" or "last row".

## When to Use
- Moves only right/down in a grid: grid DP from top and left (0062, 0063, 0064, 0221).
- Two strings compared or aligned: dp over prefix pairs (1143, 0072, 0097, 0115, 0010).
- Triangle / pyramid: fold bottom-up so every cell has two children (0120).
- Buy/sell rules (cooldown, k transactions): state machine per day (0309, 0123, 0188).
- Count combinations to reach a sum: knapsack with an item dimension (0518, 0494).
- Merging or bursting where cost depends on neighbours: interval DP, pick the last split (0312).
- Grid with "strictly increasing" moves: DFS + memo on a DAG (0329).

## Templates

### Grid DP, rolling row
```cpp
vector<int> row(n, INF); row[0] = 0;
for (auto& cells : grid) {
    row[0] += cells[0];
    for (int c = 1; c < n; c++) row[c] = cells[c] + min(row[c], row[c - 1]);   // top vs left
}
```
```python
row = [0] + [INF] * (n - 1)
for cells in grid:
    row[0] += cells[0]
    for c in range(1, n):
        row[c] = cells[c] + min(row[c], row[c - 1])
```

### Two strings over prefixes
```cpp
vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));   // row/col 0 = empty prefix
for (int i = 1; i <= m; i++)
    for (int j = 1; j <= n; j++)
        dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1   // LCS shown; edit distance,
                                        : max(dp[i - 1][j], dp[i][j - 1]);   // counting etc. change this line
```
```python
dp = [[0] * (n + 1) for _ in range(m + 1)]
for i in range(1, m + 1):
    for j in range(1, n + 1):
        dp[i][j] = dp[i-1][j-1] + 1 if a[i-1] == b[j-1] else max(dp[i-1][j], dp[i][j-1])
```

### Stock state machine (k transactions)
```python
buy, sell = [-inf] * (k + 1), [0] * (k + 1)
for p in prices:
    for j in range(1, k + 1):
        buy[j] = max(buy[j], sell[j - 1] - p)
        sell[j] = max(sell[j], buy[j] + p)
return sell[k]
```

### Interval DP (choose the last split)
```python
@cache
def best(l, r):                                   # open interval (l, r)
    return max((cost(l, k, r) + best(l, k) + best(k, r) for k in range(l + 1, r)), default=0)
```

### Memo on suffixes (pattern matching)
```python
@cache
def go(i, j):                                     # s[i:] vs p[j:]
    if j == len(p): return i == len(s)
    first = i < len(s) and p[j] in (s[i], ".")
    if j + 1 < len(p) and p[j + 1] == "*":
        return go(i, j + 2) or (first and go(i + 1, j))
    return first and go(i + 1, j + 1)
```

## Common Variations
- **Obstacles:** a blocked cell is 0 (count) or infinity (cost); don't hardcode the first row (0063).
- **Square / shape ending here:** 1 + min of the three neighbours (0221).
- **Counting matches:** add instead of max, and dp[i][0] = 1 (0115).
- **Algebra first:** turn ± signs into a subset sum, P = (total + target) / 2 (0494).
- **Loop order controls counting:** coins outside = combinations (0518), amount outside = permutations (377).
- **Unbounded k:** if 2k ≥ n, sum every rise (0188).
- **Fill from the goal backwards:** when the constraint depends on the future (health must stay ≥ 1), dp = "what's needed on entry", filled from the end (0174).
- **Count instead of max:** a largest square of side k at a corner means k squares end there, so sum the 0221 table (1277).
- **LCS reductions:** min deletions = m + n − 2·LCS (0583); longest palindromic subsequence = LCS(s, reverse(s)) (0516); shortest supersequence = walk the LCS table, emitting shared chars once (1092).
- **Interval DP, "which one first/last":** fix the split k inside (i, j), fill by increasing length: polygon apex (1039), first cut with 0/n sentinels (1547), last balloon (0312), first char's stroke (0664).
- **Distinct subsequences:** `end[c] = sum(end) + 1`, overwriting rather than adding, removes duplicates (0940).
- **Round trip = two walkers:** move both paths one step at a time; state (t, r1, r2), count a shared cell once (0741).
- **Interval DP needs extra state:** when merging depends on what's attached, add it to the key: piles-so-far (1000), boxes glued on the left (0546).
- **Exclude the previous column:** keep the best and second-best of the last row instead of scanning it (1289).

## ⚠️ Pitfalls
- **Fuzzy state:** say whether dp[i] is "first i" (prefix length) or "index i" before writing code.
- **Base row/column:** edit distance needs i and j, not 0; counting DPs need 1 for the empty target.
- **Rolling arrays:** forward vs backward sweep changes whether a value is this row or last row. Save the diagonal before overwriting.
- **C++ overflow in counting DPs:** intermediates can exceed the guaranteed answer (0063, 0518, 0115). Use `long long` or `unsigned long long`.
- **Python recursion limits** on memo over m + n or m·n depth; raise the limit or go bottom-up.
- **Greedy temptations:** grid paths, triangle and interleaving all have small counterexamples.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Grid paths: each cell from top plus left** (Medium): 0062, 0063
2. **Grid min cost, including three-parent and triangle shapes** (Medium): 0064, 0931, 0120
3. **Square ending here: 1 + min of three neighbours** (Medium): 0221, 1277
4. **Count all-1 rectangles with per-row column heights** (Medium): 1504
5. **Knapsack counting: loop order, signs as subset sum** (Medium): 0518, 0494
6. **Stock state machines: hold vs free, cooldown, fee** (Medium): 0309, 0714
7. **Two-string DP: LCS over prefixes and its reductions** (Medium): 1143, 0583, 0712, 0516
8. **Richer two-string transitions: edit distance, interleaving** (Medium): 0072, 0097
9. **Interval DP: try every split point inside (i, j)** (Medium): 1039
10. **Row DP keeping the best and second-best** (Hard): 1289
11. **Palindrome edits: n minus longest palindromic subsequence** (Hard): 1312, 1216
12. **Count subsequence matches; distinct subsequences by last letter** (Hard): 0115, 0940
13. **Rebuild the answer string by walking the LCS table** (Hard): 1092
14. **Pattern matching: wildcard star, then regex star** (Hard): 0044, 0010
15. **Backward grid DP: minimum requirement on entry** (Hard): 0174
16. **Two walkers at once: DP over step and rows** (Hard): 0741
17. **DFS + memo on an increasing grid (a DAG)** (Hard): 0329, 2328
18. **Stock with at most k transactions** (Hard): 0123, 0188
19. **Hard interval DP: which item goes first or last** (Hard): 0312, 1547, 0664
20. **Interval DP with extra state: k-way merges, glued boxes** (Hard): 1000, 0546

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0062 | [Unique Paths](01-0062-unique-paths/) | Medium | Grid DP | ✅ |
| 1 | 0063 | [Unique Paths II](02-0063-unique-paths-ii/) | Medium | Grid DP with obstacles | ✅ |
| 2 | 0064 | [Minimum Path Sum](03-0064-minimum-path-sum/) | Medium | Grid DP | ✅ |
| 2 | 0931 | [Minimum Falling Path Sum](04-0931-minimum-falling-path-sum/) | Medium | Row DP from three parents | ✅ |
| 2 | 0120 | [Triangle](05-0120-triangle/) | Medium | Bottom-up DP | ✅ |
| 3 | 0221 | [Maximal Square](06-0221-maximal-square/) | Medium | Grid DP, min of 3 neighbors | ✅ |
| 3 | 1277 | [Count Square Submatrices with All Ones](07-1277-count-square-submatrices-with-all-ones/) | Medium | Maximal-square DP, sum instead of max | ✅ |
| 4 | 1504 | [Count Submatrices With All Ones](08-1504-count-submatrices-with-all-ones/) | Medium | Column heights per row, count by bottom-right corner | ✅ |
| 5 | 0518 | [Coin Change II](09-0518-coin-change-ii/) | Medium | Unbounded knapsack (count) | ✅ |
| 5 | 0494 | [Target Sum](10-0494-target-sum/) | Medium | Subset-sum DP / memo | ✅ |
| 6 | 0309 | [Best Time to Buy and Sell Stock with Cooldown](11-0309-best-time-to-buy-and-sell-stock-with-cooldown/) | Medium | State machine DP | ✅ |
| 6 | 0714 | [Best Time to Buy and Sell Stock with Transaction Fee](12-0714-best-time-to-buy-and-sell-stock-with-transaction-fee/) | Medium | Hold/free state machine | ✅ |
| 7 | 1143 | [Longest Common Subsequence](13-1143-longest-common-subsequence/) | Medium | Two-string DP | ✅ |
| 7 | 0583 | [Delete Operation for Two Strings](14-0583-delete-operation-for-two-strings/) | Medium | LCS: m + n − 2·LCS | ✅ |
| 7 | 0712 | [Minimum ASCII Delete Sum for Two Strings](15-0712-minimum-ascii-delete-sum-for-two-strings/) | Medium | LCS-style prefix DP, cost = ASCII of deleted chars | ✅ |
| 7 | 0516 | [Longest Palindromic Subsequence](16-0516-longest-palindromic-subsequence/) | Medium | Interval DP / LCS with reverse | ✅ |
| 8 | 0072 | [Edit Distance](17-0072-edit-distance/) | Medium | Two-string DP | ✅ |
| 8 | 0097 | [Interleaving String](18-0097-interleaving-string/) | Medium | Two-string DP | ✅ |
| 9 | 1039 | [Minimum Score Triangulation of Polygon](19-1039-minimum-score-triangulation-of-polygon/) | Medium | Interval DP, apex on edge (i, j) | ✅ |
| 10 | 1289 | [Minimum Falling Path Sum II](20-1289-minimum-falling-path-sum-ii/) | Hard | Row DP with best and second-best of the previous row | ✅ |
| 11 | 1312 | [Minimum Insertion Steps to Make a String Palindrome](21-1312-minimum-insertion-steps-to-make-a-string-palindrome/) | Hard | n − longest palindromic subsequence | ✅ |
| 11 | 1216 | [Valid Palindrome III](22-1216-valid-palindrome-iii/) | Hard | Min deletions to a palindrome (n − LPS) ≤ k | ✅ |
| 12 | 0115 | [Distinct Subsequences](23-0115-distinct-subsequences/) | Hard | Two-string DP | ✅ |
| 12 | 0940 | [Distinct Subsequences II](24-0940-distinct-subsequences-ii/) | Hard | Count by last character (overwrite) | ✅ |
| 13 | 1092 | [Shortest Common Supersequence](25-1092-shortest-common-supersequence/) | Hard | LCS table + walk to build string | ✅ |
| 14 | 0044 | [Wildcard Matching](26-0044-wildcard-matching/) | Hard | Prefix DP, `*` = empty or eat one | ✅ |
| 14 | 0010 | [Regular Expression Matching](27-0010-regular-expression-matching/) | Hard | Two-string DP with star | ✅ |
| 15 | 0174 | [Dungeon Game](28-0174-dungeon-game/) | Hard | Backward grid DP (min health to enter) | ✅ |
| 16 | 0741 | [Cherry Pickup](29-0741-cherry-pickup/) | Hard | Two walkers together: DP over (step, r1, r2) | ✅ |
| 17 | 0329 | [Longest Increasing Path in a Matrix](30-0329-longest-increasing-path-in-a-matrix/) | Hard | DFS + memo | ✅ |
| 17 | 2328 | [Number of Increasing Paths in a Grid](31-2328-number-of-increasing-paths-in-a-grid/) | Hard | DFS + memo on DAG, count paths | ✅ |
| 18 | 0123 | [Best Time to Buy and Sell Stock III](32-0123-best-time-to-buy-and-sell-stock-iii/) | Hard | State machine DP (2 txns) | ✅ |
| 18 | 0188 | [Best Time to Buy and Sell Stock IV](33-0188-best-time-to-buy-and-sell-stock-iv/) | Hard | State machine DP (k txns) | ✅ |
| 19 | 0312 | [Burst Balloons](34-0312-burst-balloons/) | Hard | Interval DP (last to burst) | ✅ |
| 19 | 1547 | [Minimum Cost to Cut a Stick](35-1547-minimum-cost-to-cut-a-stick/) | Hard | Interval DP on sorted cuts + sentinels | ✅ |
| 19 | 0664 | [Strange Printer](36-0664-strange-printer/) | Hard | Interval DP, first char shares a stroke | ✅ |
| 20 | 1000 | [Minimum Cost to Merge Stones](37-1000-minimum-cost-to-merge-stones/) | Hard | Interval DP, splits step by k − 1 | ✅ |
| 20 | 0546 | [Remove Boxes](38-0546-remove-boxes/) | Hard | Interval DP with glued-count k: dp(i, j, k) | ✅ |
