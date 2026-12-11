# 17. Math & Geometry

## Core Idea
No single algorithm, just a toolbox of small, exact tricks. **Digits:** pop with `% 10` and `/ 10`, build with `r * 10 + d`, and carry from the right. **Number theory:** gcd for exact ratios, counting prime factors (Legendre), and exponentiation by squaring. **Matrices:** derive the index mapping first, e.g. (r, c) → (c, n−1−r), then find in-place moves, or spare bits and cells, that realise it. **Geometry on integers:** use reduced integer pairs and cross products, never floats. Most bugs here are overflow, rounding, or off-by-one edges, not the idea.

## When to Use
- Integer read as digits (palindrome, reverse, digit sums): pop digits, often only half (0009, 0202).
- Number stored as digits or a string: grade-school carry, right to left (0066, 0043).
- Huge exponent: squaring, O(log n) (0050).
- "How many trailing zeros / factors of p": count multiples of p, p², … (0172).
- Rotate or traverse a matrix: index mapping, transpose + reflect, or shrinking boundaries (0048, 0054).
- In-place matrix update with a simultaneous rule: encode flags in row 0 / col 0 or in spare bits (0073, 0289).
- Points and shapes: hash points or exact slopes, and fix one "anchor" or "diagonal" (2013, 0149).

## Templates

### Digits
```cpp
while (x) { int d = x % 10; x /= 10; /* use d */ }
// overflow-safe push: if (r > INT_MAX / 10 || (r == INT_MAX / 10 && d > 7)) overflow
```
```python
while x:
    x, d = divmod(x, 10)
```

### Fast power
```cpp
long long N = n; if (N < 0) x = 1 / x, N = -N;
double r = 1;
for (; N; N >>= 1, x *= x) if (N & 1) r *= x;
```
```python
r = 1
while n:
    if n & 1: r = r * x % MOD
    x = x * x % MOD; n >>= 1           # or just pow(x, n, MOD)
```

### Matrix transforms
```python
# clockwise:         transpose, then reverse each row
# counter-clockwise: transpose, then reverse the row order
for r in range(n):
    for c in range(r + 1, n):
        m[r][c], m[c][r] = m[c][r], m[r][c]
```

### Spiral / boundaries
```python
t, b, l, r = 0, m - 1, 0, n - 1
while t <= b and l <= r:
    # top row l..r, t++; right col t..b, r--
    # if t <= b: bottom row r..l, b--
    # if l <= r: left col b..t, l++
```

### Exact slope key
```python
g = gcd(dx, dy); dx, dy = dx // g, dy // g
if dx < 0 or (dx == 0 and dy < 0): dx, dy = -dx, -dy
```

## Common Variations
- **Palindrome without strings:** reverse only half, and reject trailing zeros (0009).
- **Implicit sequences that might loop:** cycle detection with a set or Floyd (0202).
- **Modular exponentiation:** the same squaring loop with `% MOD`.
- **Counter-clockwise or 180° rotation:** a different pair of reflections.
- **Infinite Game of Life:** a set of live cells instead of a grid.
- **Rectangles instead of squares:** fix the diagonal and check the other two corners in a set.
- **Fill instead of read a spiral:** same four-bound walk, writing 1..n² (0059).
- **Base conversion with no zero digit:** subtract 1 before each `% 26` (0168).
- **Huge exponent as digits:** a^(10e+d) = (a^e)^10 · a^d, reduce mod m at every step (0372).
- **Two points fix an axis-aligned rectangle:** a diagonal pair plus a hash-set lookup of the other two corners (0939).
- **Spiral that may leave the grid:** walk runs of length 1,1,2,2,3,3,... and keep only in-bounds cells (0885).
- **Rotated rectangles:** two point pairs with the same midpoint and the same length are the diagonals of a rectangle (0963).
- **k-th permutation without generating:** blocks of (i−1)! share a leading digit; pick digits by dividing the 0-based k (0060).

## ⚠️ Pitfalls
- **Overflow:** `-INT_MIN`, `r * 10 + d`, intermediate products. Widen to `long long` or pre-check.
- **Floats for slopes or equality:** rounding merges distinct values. Use integer pairs or cross products.
- **Negative `%` and `/`:** C++ truncates towards 0, Python floors. Handle the sign first.
- **In-place matrix updates** that read already-overwritten cells. Encode, or order the passes carefully.
- **Edge shapes:** single row or column, 1×1, n = 0 or 1.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Peel digits with % and /** (Easy): 0009
2. **Add with carry from the right** (Easy): 0066, 0415
3. **Bijective base-26 conversion** (Easy): 0168
4. **Detect cycles in repeated transforms** (Easy): 0202
5. **Index mapping in a matrix** (Easy): 0867
6. **Rotate = transpose plus reverse** (Medium): 0048
7. **Spiral walks: shrinking bounds, then outward runs** (Medium): 0054, 0059, 0885
8. **Reuse the matrix itself as marker storage** (Medium): 0073, 0289
9. **Count factors instead of computing the factorial** (Medium): 0172
10. **Sieve multiples starting from p squared** (Medium): 0204
11. **Exponentiation by squaring** (Medium): 0050
12. **Modular power over a digit-array exponent** (Medium): 0372
13. **Grade-school multiplication on strings** (Medium): 0043
14. **Long division with bit shifts, overflow care** (Medium): 0029
15. **Rectangles from diagonals: corners, then midpoints** (Medium): 2013, 0939, 0963
16. **Factorial number system picks each digit** (Hard): 0060
17. **Slopes as reduced fractions in a hashmap** (Hard): 0149

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0009 | [Palindrome Number](01-0009-palindrome-number/) | Easy | Reverse half the number | ✅ |
| 2 | 0066 | [Plus One](02-0066-plus-one/) | Easy | Carry from the end | ✅ |
| 2 | 0415 | [Add Strings](03-0415-add-strings/) | Easy | Right-to-left digits with carry | ✅ |
| 3 | 0168 | [Excel Sheet Column Title](04-0168-excel-sheet-column-title/) | Easy | Bijective base 26 (n-1 first) | ✅ |
| 4 | 0202 | [Happy Number](05-0202-happy-number/) | Easy | Cycle detection (fast/slow) | ✅ |
| 5 | 0867 | [Transpose Matrix](06-0867-transpose-matrix/) | Easy | New n × m matrix | ✅ |
| 6 | 0048 | [Rotate Image](07-0048-rotate-image/) | Medium | Transpose + reverse rows | ✅ |
| 7 | 0054 | [Spiral Matrix](08-0054-spiral-matrix/) | Medium | Shrinking boundaries | ✅ |
| 7 | 0059 | [Spiral Matrix II](09-0059-spiral-matrix-ii/) | Medium | Shrinking boundaries (fill) | ✅ |
| 7 | 0885 | [Spiral Matrix III](10-0885-spiral-matrix-iii/) | Medium | Outward spiral, runs 1,1,2,2,... | ✅ |
| 8 | 0073 | [Set Matrix Zeroes](11-0073-set-matrix-zeroes/) | Medium | First row/col as markers | ✅ |
| 8 | 0289 | [Game of Life](12-0289-game-of-life/) | Medium | In-place state encoding | ✅ |
| 9 | 0172 | [Factorial Trailing Zeroes](13-0172-factorial-trailing-zeroes/) | Medium | Count factors of 5 | ✅ |
| 10 | 0204 | [Count Primes](14-0204-count-primes/) | Medium | Sieve of Eratosthenes | ✅ |
| 11 | 0050 | [Pow(x, n)](15-0050-powx-n/) | Medium | Fast exponentiation | ✅ |
| 12 | 0372 | [Super Pow](16-0372-super-pow/) | Medium | Modular power, exponent digit by digit | ✅ |
| 13 | 0043 | [Multiply Strings](17-0043-multiply-strings/) | Medium | Grade-school multiplication | ✅ |
| 14 | 0029 | [Divide Two Integers](18-0029-divide-two-integers/) | Medium | Bit-shift long division | ✅ |
| 15 | 2013 | [Detect Squares](19-2013-detect-squares/) | Medium | Point counts + diagonal | ✅ |
| 15 | 0939 | [Minimum Area Rectangle](20-0939-minimum-area-rectangle/) | Medium | Diagonal pairs + point set | ✅ |
| 15 | 0963 | [Minimum Area Rectangle II](21-0963-minimum-area-rectangle-ii/) | Medium | Group pairs by (midpoint, length) | ✅ |
| 16 | 0060 | [Permutation Sequence](22-0060-permutation-sequence/) | Hard | Factorial number system | ✅ |
| 17 | 0149 | [Max Points on a Line](23-0149-max-points-on-a-line/) | Hard | Slope hashmap (gcd) | ✅ |
