/*
 * 1707. Maximum XOR With an Element From Array  |  Hard  |  Tries
 * Link: https://leetcode.com/problems/maximum-xor-with-an-element-from-array/
 *
 * Problem: For each query [x, m], max of x XOR nums[j] over nums[j] <= m,
 *          or -1 if no element is <= m.
 *
 * Examples:
 *   nums=[0,1,2,3,4],     queries=[[3,1],[1,3],[5,6]]     -> [3,3,7]
 *   nums=[5,2,4,6,6,3],   queries=[[12,4],[8,1],[6,3]]    -> [15,-1,5]
 *   nums=[7],             queries=[[0,7],[0,6]]           -> [7,-1]
 *
 * Approaches:
 *   1. Brute force                         O(n*q) time, O(1) extra
 *   2. Offline sort + binary trie  ⭐      O(n log n + q log q + 30(n+q)), O(30n)   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Brute Force ----------
vector<int> maximizeXorBrute(const vector<int>& nums, const vector<vector<int>>& queries) {
    vector<int> res;
    for (auto& q : queries) {
        int best = -1;
        for (int v : nums)
            if (v <= q[1]) best = max(best, v ^ q[0]);
        res.push_back(best);
    }
    return res;
}

// ---------- Approach 2: Offline Sort + Binary Trie ⭐ ----------
vector<int> maximizeXor(vector<int> nums, const vector<vector<int>>& queries) {
    const int BITS = 30;
    vector<array<int, 2>> trie(1, {0, 0});     // node 0 = root; child 0 means "none"
    auto insert = [&](int v) {
        int cur = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int bit = v >> b & 1;
            if (!trie[cur][bit]) { trie[cur][bit] = trie.size(); trie.push_back({0, 0}); }
            cur = trie[cur][bit];
        }
    };
    sort(nums.begin(), nums.end());
    vector<int> order(queries.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return queries[a][1] < queries[b][1]; });
    vector<int> res(queries.size());
    size_t i = 0;
    for (int qi : order) {
        int x = queries[qi][0], m = queries[qi][1];
        while (i < nums.size() && nums[i] <= m) insert(nums[i++]);   // trie only grows
        if (i == 0) { res[qi] = -1; continue; }
        int cur = 0, best = 0;
        for (int b = BITS - 1; b >= 0; b--) {
            int want = (x >> b & 1) ^ 1;       // opposite bit sets this XOR bit
            if (trie[cur][want]) { best |= 1 << b; cur = trie[cur][want]; }
            else cur = trie[cur][want ^ 1];
        }
        res[qi] = best;
    }
    return res;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<pair<vector<int>, vector<vector<int>>>> tests = {
        {{0, 1, 2, 3, 4}, {{3, 1}, {1, 3}, {5, 6}}}, {{5, 2, 4, 6, 6, 3}, {{12, 4}, {8, 1}, {6, 3}}}, {{7}, {{0, 7}, {0, 6}}}};
    for (auto& [nums, qs] : tests) {
        cout << "brute: " << str(maximizeXorBrute(nums, qs)) << "\n";
        cout << "trie : " << str(maximizeXor(nums, qs)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<array<int,2>> as a node pool is faster and simpler than new'd TrieNode pointers.
 * - iota + sort with a lambda sorts query indices by limit while keeping original positions.
 * - v >> b & 1 extracts bit b (>> binds tighter than &).
 */
