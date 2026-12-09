/*
 * 0698. Partition to K Equal Sum Subsets  |  Medium  |  Backtracking
 * Link: https://leetcode.com/problems/partition-to-k-equal-sum-subsets/
 *
 * Problem: Can nums be split into k non-empty subsets with equal sums?
 *
 * Examples:
 *   [4,3,2,3,5,2,1], k=4                      -> true
 *   [1,2,3,4], k=3                            -> false
 *   [2,2,2,2,3,4,5], k=4                      -> false
 *   [1,1,1,1], k=4                            -> true
 *   [10,10,10,7,7,7,7,7,7,6,6,6], k=3         -> true
 *
 * Approaches:
 *   1. Bucket backtracking         O(k^n) worst time, O(n + k) space
 *   2. Bitmask DP  ⭐              O(n * 2^n) time, O(2^n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Bucket Backtracking ----------
bool place(const vector<int>& nums, size_t i, vector<int>& bucket, int target) {
    if (i == nums.size()) return true;         // every number placed without overflow
    for (size_t b = 0; b < bucket.size(); b++) {
        if (bucket[b] + nums[i] > target) continue;
        bucket[b] += nums[i];
        if (place(nums, i + 1, bucket, target)) return true;
        bucket[b] -= nums[i];
        if (bucket[b] == 0) break;             // other empty buckets are identical: skip them
    }
    return false;
}

bool canPartitionKSubsetsBuckets(vector<int> nums, int k) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if (total % k) return false;
    int target = total / k;
    sort(nums.rbegin(), nums.rend());          // big first: fail fast
    if (nums[0] > target) return false;
    vector<int> bucket(k, 0);
    return place(nums, 0, bucket, target);
}

// ---------- Approach 2: Bitmask DP ⭐ ----------
bool canPartitionKSubsets(const vector<int>& nums, int k) {
    int n = nums.size(), total = accumulate(nums.begin(), nums.end(), 0);
    if (total % k) return false;
    int target = total / k;
    vector<int> dp(1 << n, -1);                // remainder in the current subset, -1 = unreachable
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] < 0) continue;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) continue;
            if (dp[mask] + nums[i] > target) continue;   // must fit in the current subset
            dp[mask | 1 << i] = (dp[mask] + nums[i]) % target;
        }
    }
    return dp[(1 << n) - 1] == 0;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{4, 3, 2, 3, 5, 2, 1}, 4}, {{1, 2, 3, 4}, 3}, {{2, 2, 2, 2, 3, 4, 5}, 4},
                                            {{1, 1, 1, 1}, 4}, {{10, 10, 10, 7, 7, 7, 7, 7, 7, 6, 6, 6}, 3}};
    cout << boolalpha;
    for (auto& [nums, k] : tests) {
        cout << "buckets: " << canPartitionKSubsetsBuckets(nums, k) << "\n";
        cout << "bitmask: " << canPartitionKSubsets(nums, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - sort(v.rbegin(), v.rend()) sorts descending.
 * - mask | 1 << i: << binds tighter than |, so this sets bit i.
 * - vector<int> dp(1 << n, -1) allocates 2^n states initialised to "unreachable".
 * - cout << boolalpha prints true/false.
 */
