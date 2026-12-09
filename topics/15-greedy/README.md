# 15. Greedy

## Core Idea
A greedy algorithm makes the locally best choice at each step and never revisits it. It's correct only when you can argue that some optimal answer agrees with that choice. The usual arguments are an **exchange argument** (swapping your choice into any optimal solution doesn't make it worse) or an **invariant** (the "reachable prefix" stays a prefix, a negative running sum never helps). Most greedy problems here are one linear pass tracking one or two running values; the hard part is the proof, not the code.

## When to Use
- Best contiguous sum: drop a negative running prefix (Kadane: 0053, 0918).
- "Can I reach / how few steps": track the farthest reach, or BFS levels without a queue (0055, 0045).
- Circular route with a running balance: reset the start when the balance goes negative (0134).
- Grouping sorted values into runs: the smallest remaining item must start a group (0846).
- Cut a sequence as early as possible: extend a boundary to each element's last occurrence (0763).
- Wildcards with many interpretations: track the range of possible states (0678).
- Unlimited trades: collect every rise (0122).
- Two-sided neighbour constraints: one pass per side, combine with max (0135).
- Filter-then-merge with monotone operations: discard anything that overshoots (1899).

## Templates

### Kadane
```cpp
int best = nums[0], cur = nums[0];
for (int i = 1; i < n; i++) {
    cur = max(nums[i], cur + nums[i]);   // extend or restart
    best = max(best, cur);
}
```
```python
best = cur = nums[0]
for x in nums[1:]:
    cur = max(x, cur + x)
    best = max(best, cur)
```

### Farthest reach / BFS levels
```python
jumps = end = farthest = 0
for i in range(len(nums) - 1):
    farthest = max(farthest, i + nums[i])
    if i == end:                          # level finished
        jumps += 1
        end = farthest
```

### Running balance with reset
```python
start = tank = 0
for i, d in enumerate(deltas):
    tank += d
    if tank < 0:
        start, tank = i + 1, 0
return start if sum(deltas) >= 0 else -1
```

### Range of possible states
```python
lo = hi = 0
for ch in s:
    lo += 1 if ch == "(" else -1
    hi += -1 if ch == ")" else 1
    if hi < 0: return False
    lo = max(lo, 0)
return lo == 0
```

## Common Variations
- **Circular arrays:** total minus the worst block (0918) or a total-balance check (0134).
- **Greedy + sort:** sort first so the "smallest/earliest" choice is cheap to find (0846, intervals).
- **Two passes:** left-to-right and right-to-left, combined with max/min (0135, also 0042 and 0238).
- **Greedy vs DP:** when a greedy fails (caps, fees, cooldowns), fall back to a state-machine DP (0122 vs 0309/0188).
- **Interval cover with the fewest pieces:** `reach[start] = max end`, then the Jump Game II sweep; −1 when reach doesn't move past i (1024, 1326).
- **Consecutive runs of length ≥ 3:** extend a run ending at x − 1 before starting x, x+1, x+2 (0659); fixed size k → the smallest value starts count[x] groups (0846, 1296).

## ⚠️ Pitfalls
- **No proof:** if you can't sketch an exchange argument or invariant, try a small counterexample before coding.
- **Seeding with 0** in Kadane-style code breaks all-negative inputs; seed with the first element.
- **Off-by-one at the end:** Jump Game II must not count a jump from the last index.
- **Forgetting the global feasibility check** (gas total, divisibility in 0846) before the greedy pass.
- **C++ `map[]` insertion** while iterating an ordered map; use `find`.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Take every profitable step** (Medium): 0122
2. **Discard what overshoots, then check coverage** (Medium): 1899
3. **Kadane: drop a negative running sum** (Medium): 0053
4. **Circular max = total minus min subarray** (Medium): 0918
5. **Track the farthest reachable index** (Medium): 0055, 0045
6. **Interval cover as jump levels** (Medium): 1024
7. **Cut at the last-occurrence boundary** (Medium): 0763
8. **Reset the start when the tank goes negative** (Medium): 0134
9. **Smallest value must start a group** (Medium): 0846, 1296
10. **Extend existing runs before starting new ones** (Medium): 0659
11. **Track a range of possible open counts** (Medium): 0678
12. **Two passes for constraints toward both neighbours** (Hard): 0135
13. **Taps become intervals, then jump greedy** (Hard): 1326

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0122 | [Best Time to Buy and Sell Stock II](01-0122-best-time-to-buy-and-sell-stock-ii/) | Medium | Sum positive deltas | ✅ |
| 2 | 1899 | [Merge Triplets to Form Target Triplet](02-1899-merge-triplets-to-form-target-triplet/) | Medium | Filter valid triplets | ✅ |
| 3 | 0053 | [Maximum Subarray](03-0053-maximum-subarray/) | Medium | Kadane | ✅ |
| 4 | 0918 | [Maximum Sum Circular Subarray](04-0918-maximum-sum-circular-subarray/) | Medium | Kadane on max & min | ✅ |
| 5 | 0055 | [Jump Game](05-0055-jump-game/) | Medium | Track farthest reach | ✅ |
| 5 | 0045 | [Jump Game II](06-0045-jump-game-ii/) | Medium | BFS-style level greedy | ✅ |
| 6 | 1024 | [Video Stitching](07-1024-video-stitching/) | Medium | Interval cover as Jump Game II | ✅ |
| 7 | 0763 | [Partition Labels](08-0763-partition-labels/) | Medium | Last occurrence + window end | ✅ |
| 8 | 0134 | [Gas Station](09-0134-gas-station/) | Medium | Reset start on negative tank | ✅ |
| 9 | 0846 | [Hand of Straights](10-0846-hand-of-straights/) | Medium | Sorted counts, build from min | ✅ |
| 9 | 1296 | [Divide Array in Sets of K Consecutive Numbers](11-1296-divide-array-in-sets-of-k-consecutive-numbers/) | Medium | Smallest value starts a group (sorted counts) | ✅ |
| 10 | 0659 | [Split Array into Consecutive Subsequences](12-0659-split-array-into-consecutive-subsequences/) | Medium | count + tails, extend before starting | ✅ |
| 11 | 0678 | [Valid Parenthesis String](13-0678-valid-parenthesis-string/) | Medium | Track min/max open count | ✅ |
| 12 | 0135 | [Candy](14-0135-candy/) | Hard | Two passes L→R, R→L | ✅ |
| 13 | 1326 | [Minimum Number of Taps to Open to Water a Garden](15-1326-minimum-number-of-taps-to-open-to-water-a-garden/) | Hard | Taps → intervals, Jump Game II sweep | ✅ |
