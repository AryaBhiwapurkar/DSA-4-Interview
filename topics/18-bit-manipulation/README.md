# 18. Bit Manipulation

## Core Idea
Treat an integer as 32 independent switches. A handful of identities do most of the work: `x ^ x = 0` and `x ^ 0 = x` (pairs cancel), `x & (x - 1)` clears the lowest set bit, `x & -x` isolates it, and `(x >> k) & 1` reads bit k. When a whole-number trick doesn't fit (three copies, a range of numbers), work **one bit position at a time**. The language details are where people slip: signed shifts, overflow of `1 << 31`, and Python's unbounded integers with infinite sign bits.

## When to Use
- Every element twice except one: XOR everything (0136); missing value in 0..n: XOR indices and values (0268).
- Every element three times except one: count each bit mod 3 (0137).
- Count set bits: `n & (n - 1)` loop (0191); for all 0..n: DP on `i >> 1` (0338).
- Reverse or rebuild a fixed-width pattern: pop the low bit, push onto the result, 32 times (0190).
- Add without `+`: XOR is the sum without carries, `(a & b) << 1` is the carries (0371).
- Add numbers given as strings: right-to-left with a carry (0067).
- Digits instead of bits, with overflow: pop/push with a pre-check (0007).
- AND over a range: the common binary prefix (0201).

## Templates

### Core identities
```cpp
x & 1            // lowest bit (odd?)
(x >> k) & 1     // bit k
x & (x - 1)      // clear lowest set bit
x & -x           // lowest set bit alone
x | (1u << k)    // set bit k
x & ~(1u << k)   // clear bit k
```
```python
x & 1; (x >> k) & 1; x & (x - 1); x & -x
x & 0xFFFFFFFF                     # force 32-bit view
x if x < 2**31 else x - 2**32      # back to signed
```

### Count / fold bits
```python
while n:                 # popcount
    n &= n - 1; count += 1
for b in range(32):      # per-bit counting
    total = sum((x >> b) & 1 for x in nums)
```

### Add with carry
```python
while b:
    a, b = (a ^ b) & MASK, ((a & b) << 1) & MASK
```

### Overflow-safe digit push (32-bit)
```cpp
if (r > INT_MAX / 10 || (r == INT_MAX / 10 && d > 7)) return 0;
if (r < INT_MIN / 10 || (r == INT_MIN / 10 && d < -8)) return 0;
r = r * 10 + d;
```

## Common Variations
- **k copies except one:** count bits mod k (0137 with k = 3).
- **Two singles:** XOR all, split by the lowest set bit of the XOR (LC 260).
- **Power of two:** `n > 0 && (n & (n - 1)) == 0`.
- **Subsets as bitmasks:** iterate `mask` from 0 to 2ⁿ − 1, test bit j with `mask >> j & 1`.
- **Two singles instead of one:** XOR all, then split on `x & -x` (0260).
- **Sum over all pairs:** count per bit, k · (n − k) (0477).
- **Single-bit test:** `n > 0 && (n & (n-1)) == 0` (0231).

## ⚠️ Pitfalls
- **Signed right shift** drags the sign bit in C++/Java; use `uint32_t` (or `>>>`).
- **`1 << 31` on int** overflows; use `1u << 31` or `1LL << 31`.
- **Python negatives:** infinite sign bits, so `while n:` never ends and results need 32-bit masking.
- **Precedence:** `x & 1 == 0` is `x & (1 == 0)`; `a + b & 1` is `(a + b) & 1`. Parenthesise.
- **Exactly 32 iterations** when reversing; stopping at n == 0 drops zeros.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **XOR cancels pairs** (Easy): 0136, 0268
2. **n & (n-1) clears the lowest set bit** (Easy): 0191, 0231, 0461
3. **Reuse smaller answers: bits of i >> 1** (Easy): 0338
4. **Shift bits out and build the result** (Easy): 0190
5. **Binary addition with carry** (Easy): 0067
6. **Digit reversal with overflow checks** (Medium): 0007
7. **Add with XOR and shifted AND carry** (Medium): 0371
8. **Split by the lowest differing bit** (Medium): 0260
9. **Count each bit position mod 3** (Medium): 0137
10. **Per-bit counting across all pairs** (Medium): 0477
11. **Common binary prefix of a range** (Medium): 0201

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0136 | [Single Number](01-0136-single-number/) | Easy | XOR | ✅ |
| 1 | 0268 | [Missing Number](02-0268-missing-number/) | Easy | XOR / sum formula | ✅ |
| 2 | 0191 | [Number of 1 Bits](03-0191-number-of-1-bits/) | Easy | n & (n-1) | ✅ |
| 2 | 0231 | [Power of Two](04-0231-power-of-two/) | Easy | n > 0 && n & (n-1) == 0 | ✅ |
| 2 | 0461 | [Hamming Distance](05-0461-hamming-distance/) | Easy | popcount(x ^ y) | ✅ |
| 3 | 0338 | [Counting Bits](06-0338-counting-bits/) | Easy | DP on bits | ✅ |
| 4 | 0190 | [Reverse Bits](07-0190-reverse-bits/) | Easy | Shift and build | ✅ |
| 5 | 0067 | [Add Binary](08-0067-add-binary/) | Easy | Carry addition | ✅ |
| 6 | 0007 | [Reverse Integer](09-0007-reverse-integer/) | Medium | Digit pop with overflow check | ✅ |
| 7 | 0371 | [Sum of Two Integers](10-0371-sum-of-two-integers/) | Medium | XOR + carry | ✅ |
| 8 | 0260 | [Single Number III](11-0260-single-number-iii/) | Medium | XOR all, split by lowest set bit | ✅ |
| 9 | 0137 | [Single Number II](12-0137-single-number-ii/) | Medium | Bit counting mod 3 | ✅ |
| 10 | 0477 | [Total Hamming Distance](13-0477-total-hamming-distance/) | Medium | Per-bit ones × zeros | ✅ |
| 11 | 0201 | [Bitwise AND of Numbers Range](14-0201-bitwise-and-of-numbers-range/) | Medium | Common prefix | ✅ |
