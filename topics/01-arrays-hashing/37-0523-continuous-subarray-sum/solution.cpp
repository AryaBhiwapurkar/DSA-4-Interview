/*
 * 0523. Continuous Subarray Sum  |  Medium  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/continuous-subarray-sum/
 *
 * Problem: Is there a subarray of length >= 2 whose sum is a multiple of k?
 *
 * Examples:
 *   [23,2,4,6,7],  k = 6   -> true
 *   [23,2,6,4,7],  k = 6   -> true
 *   [23,2,6,4,7],  k = 13  -> false
 *   [5,0,0,0],     k = 3   -> true
 *   [1,2,12],      k = 6   -> false
 *   [0],           k = 1   -> false
 *
 * Approaches:
 *   1. All subarrays, running sum          O(n^2) time, O(1) space
 *   2. Prefix mod + first-index map  ⭐    O(n) time, O(min(n,k)) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: All Subarrays with Running Sum ----------
bool checkSubarraySumBrute(const vector<int>& nums, int k) {
    int n = nums.size();
    for (int i = 0; i < n; i++) {
        long long sum = nums[i];
        for (int j = i + 1; j < n; j++) {
            sum += nums[j];
            if (sum % k == 0) return true;     // length j - i + 1 >= 2
        }
    }
    return false;
}

// ---------- Approach 2: Prefix Mod + First-index Map ⭐ ----------
bool checkSubarraySum(const vector<int>& nums, int k) {
    unordered_map<long long, int> first{{0, -1}};   // remainder -> earliest prefix index
    long long r = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        r = (r + nums[i]) % k;                       // long long: r + nums[i] can pass INT_MAX
        auto it = first.find(r);
        if (it == first.end()) first[r] = i;         // keep only the first index
        else if (i - it->second >= 2) return true;
    }
    return false;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{23, 2, 4, 6, 7}, 6}, {{23, 2, 6, 4, 7}, 6}, {{23, 2, 6, 4, 7}, 13},
                                            {{5, 0, 0, 0}, 3},     {{1, 2, 12}, 6},        {{0}, 1}};
    cout << boolalpha;
    for (auto& [nums, k] : tests) {
        cout << "brute : " << checkSubarraySumBrute(nums, k) << "\n";
        cout << "prefix: " << checkSubarraySum(nums, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - unordered_map<long long,int> first{{0, -1}}; seeds the map in its constructor.
 * - auto it = m.find(x); avoids the insert-on-read of m[x].
 * - Widen to long long before adding when a sum can pass INT_MAX.
 */
