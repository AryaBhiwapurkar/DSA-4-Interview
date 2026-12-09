/*
 * 0307. Range Sum Query - Mutable  |  Medium  |  Advanced Data Structures
 * Link: https://leetcode.com/problems/range-sum-query-mutable/
 *
 * Problem: Array class with update(i, val) (set) and sumRange(l, r) (inclusive), interleaved.
 *
 * Examples:
 *   NumArray([1,3,5]), sumRange(0,2), update(1,2), sumRange(0,2)
 *     -> [null,9,null,8]
 *   NumArray([-1,4,2,0,5]), sumRange(1,3), update(0,10), sumRange(0,4), update(4,-5), sumRange(2,4)
 *     -> [null,6,null,21,null,-3]
 *
 * Approaches:
 *   1. Plain array                    update O(1), sum O(n), O(n) space
 *   2. Fenwick tree  ⭐               O(log n) per call, O(n) space   <- go-to
 *   3. Segment tree (iterative)       O(log n) per call, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Plain Array ----------
class NumArrayBrute {
    vector<int> a;
public:
    NumArrayBrute(const vector<int>& nums) : a(nums) {}
    void update(int i, int val) { a[i] = val; }
    int sumRange(int l, int r) { return accumulate(a.begin() + l, a.begin() + r + 1, 0); }
};

// ---------- Approach 2: Fenwick Tree ⭐ ----------
class NumArray {
    vector<int> a, t;                          // a = current values, t = Fenwick (1-based)
    int n;
    void add(int i, int d) { for (i++; i <= n; i += i & -i) t[i] += d; }
    int prefix(int i) {                        // sum of the first i elements
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
public:
    NumArray(const vector<int>& nums) : a(nums), t(nums.size() + 1, 0), n(nums.size()) {
        for (int i = 0; i < n; i++) add(i, nums[i]);
    }
    void update(int i, int val) {
        add(i, val - a[i]);                    // set = add the difference
        a[i] = val;
    }
    int sumRange(int l, int r) { return prefix(r + 1) - prefix(l); }
};

// ---------- Approach 3: Segment Tree (iterative) ----------
class NumArraySegTree {
    int n;
    vector<int> t;                             // leaves at t[n..2n)
public:
    NumArraySegTree(const vector<int>& nums) : n(nums.size()), t(2 * nums.size()) {
        for (int i = 0; i < n; i++) t[n + i] = nums[i];
        for (int i = n - 1; i > 0; i--) t[i] = t[2 * i] + t[2 * i + 1];
    }
    void update(int i, int val) {
        for (t[i += n] = val; i > 1; i >>= 1) t[i >> 1] = t[i] + t[i ^ 1];   // i ^ 1 = sibling
    }
    int sumRange(int l, int r) {
        int s = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {   // half-open [l, r)
            if (l & 1) s += t[l++];
            if (r & 1) s += t[--r];
        }
        return s;
    }
};

// ---------- Driver ----------
using Ops = vector<tuple<string, int, int>>;

template <class T> string run(const vector<int>& nums, const Ops& ops) {
    T obj(nums);
    string out = "[null";
    for (auto& [op, x, y] : ops) {
        if (op == "update") { obj.update(x, y); out += ",null"; }
        else out += "," + to_string(obj.sumRange(x, y));
    }
    return out + "]";
}

int main() {
    vector<pair<vector<int>, Ops>> tests = {
        {{1, 3, 5}, {{"sumRange", 0, 2}, {"update", 1, 2}, {"sumRange", 0, 2}}},
        {{-1, 4, 2, 0, 5}, {{"sumRange", 1, 3}, {"update", 0, 10}, {"sumRange", 0, 4}, {"update", 4, -5}, {"sumRange", 2, 4}}}};
    for (auto& [nums, ops] : tests) {
        cout << "brute  : " << run<NumArrayBrute>(nums, ops) << "\n";
        cout << "fenwick: " << run<NumArray>(nums, ops) << "\n";
        cout << "segtree: " << run<NumArraySegTree>(nums, ops) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - i & -i isolates the lowest set bit: the size of the block Fenwick cell i covers.
 * - for (t[i += n] = val; ...) assigns the leaf and moves i in one expression.
 * - template <class T> run(...) replays the same operations on every implementation.
 * - Members are initialised in declaration order (a, t, n), not initialiser-list order.
 */
