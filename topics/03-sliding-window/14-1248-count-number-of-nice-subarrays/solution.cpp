/*
 * 1248. Count Number of Nice Subarrays  |  Medium  |  Sliding Window
 * Link: https://leetcode.com/problems/count-number-of-nice-subarrays/
 *
 * Problem: Count subarrays containing exactly k odd numbers.
 *
 * Examples:
 *   [1,1,2,1,1], k=3                 -> 2
 *   [2,4,6], k=1                     -> 0
 *   [2,2,2,1,2,2,1,2,2,2], k=2       -> 16
 *   [1], k=1                         -> 1
 *
 * Approaches:
 *   1. Brute force                        O(n^2) time, O(1) space
 *   2. Prefix odd counts + hashmap        O(n) time, O(n) space
 *   3. atMost(k) - atMost(k-1)  ⭐        O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Brute Force ----------
long long numberOfSubarraysBrute(const vector<int>& nums, int k) {
    long long cnt = 0;
    for (size_t i = 0; i < nums.size(); i++) {
        int odds = 0;
        for (size_t j = i; j < nums.size(); j++) {
            odds += nums[j] & 1;
            if (odds == k) cnt++;
            else if (odds > k) break;
        }
    }
    return cnt;
}

// ---------- Approach 2: Prefix Odd Counts + Hashmap ----------
long long numberOfSubarraysPrefix(const vector<int>& nums, int k) {
    vector<int> freq(nums.size() + 1, 0);      // freq[c] = prefixes with c odds
    freq[0] = 1;                               // empty prefix
    long long cnt = 0;
    int c = 0;
    for (int x : nums) {
        c += x & 1;
        if (c >= k) cnt += freq[c - k];
        freq[c]++;
    }
    return cnt;
}

// ---------- Approach 3: atMost(k) - atMost(k-1) ⭐ ----------
long long atMost(const vector<int>& nums, int k) {
    if (k < 0) return 0;
    long long cnt = 0;
    int l = 0, odds = 0;
    for (int r = 0; r < (int)nums.size(); r++) {
        odds += nums[r] & 1;
        while (odds > k) odds -= nums[l++] & 1;
        cnt += r - l + 1;                      // every subarray ending at r with start >= l
    }
    return cnt;
}

long long numberOfSubarrays(const vector<int>& nums, int k) { return atMost(nums, k) - atMost(nums, k - 1); }

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 1, 2, 1, 1}, 3}, {{2, 4, 6}, 1}, {{2, 2, 2, 1, 2, 2, 1, 2, 2, 2}, 2}, {{1}, 1}};
    for (auto& [v, k] : tests) {
        cout << "brute : " << numberOfSubarraysBrute(v, k) << "\n";
        cout << "prefix: " << numberOfSubarraysPrefix(v, k) << "\n";
        cout << "atMost: " << numberOfSubarrays(v, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - x & 1 is 1 for odd, 0 for even (also correct for negatives in two's complement).
 * - A vector indexed by count replaces a hashmap when counts are bounded by n.
 * - long long for counts of subarrays: up to n(n+1)/2.
 */
