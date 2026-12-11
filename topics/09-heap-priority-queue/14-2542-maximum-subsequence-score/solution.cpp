/*
 * 2542. Maximum Subsequence Score  |  Medium  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/maximum-subsequence-score/
 *
 * Problem: Pick exactly k indices; score = sum(nums1 picks) * min(nums2 picks).
 *          Return the max score.
 *
 * Examples:
 *   nums1=[1,3,3,2],   nums2=[2,1,3,4],    k=3   -> 12
 *   nums1=[4,2,3,1,1], nums2=[7,5,10,9,6], k=1   -> 30
 *   nums1=[2,1,14,12], nums2=[11,7,13,6],  k=3   -> 168
 *   nums1=[5],         nums2=[0],          k=1   -> 0
 *
 * Approaches:
 *   1. Try every k-subset                  O(C(n,k) * k) time, O(k) space
 *   2. Sort by nums2 + min-heap  ⭐        O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Try Every k-subset ----------
long long maxScoreBrute(const vector<int>& a, const vector<int>& b, int k) {
    int n = a.size();
    long long best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) != k) continue;
        long long sum = 0;
        int mn = INT_MAX;
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) { sum += a[i]; mn = min(mn, b[i]); }
        best = max(best, sum * mn);
    }
    return best;
}

// ---------- Approach 2: Sort by nums2 + Min-heap ⭐ ----------
long long maxScore(const vector<int>& nums1, const vector<int>& nums2, int k) {
    int n = nums1.size();
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int x, int y) { return nums2[x] > nums2[y]; });   // min factor descending
    priority_queue<int, vector<int>, greater<int>> heap;   // the k largest nums1 so far
    long long sum = 0, best = 0;
    for (int i : idx) {
        heap.push(nums1[i]);
        sum += nums1[i];
        if ((int)heap.size() > k) { sum -= heap.top(); heap.pop(); }
        if ((int)heap.size() == k) best = max(best, sum * nums2[i]);   // nums2[i] is the min of this group
    }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<tuple<vector<int>, vector<int>, int>> tests = {
        {{1, 3, 3, 2}, {2, 1, 3, 4}, 3},
        {{4, 2, 3, 1, 1}, {7, 5, 10, 9, 6}, 1},
        {{2, 1, 14, 12}, {11, 7, 13, 6}, 3},
        {{5}, {0}, 1}};
    for (auto& [a, b, k] : tests) {
        cout << "brute: " << maxScoreBrute(a, b, k) << "\n";
        cout << "heap : " << maxScore(a, b, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - iota + sort with a lambda sorts indices by another array's values.
 * - priority_queue<int, vector<int>, greater<int>> is a min-heap.
 * - __builtin_popcount(mask) counts set bits (subset size) in the brute force.
 */
