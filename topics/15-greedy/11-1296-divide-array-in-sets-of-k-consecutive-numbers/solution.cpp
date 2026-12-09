/*
 * 1296. Divide Array in Sets of K Consecutive Numbers  |  Medium  |  Greedy
 * Link: https://leetcode.com/problems/divide-array-in-sets-of-k-consecutive-numbers/
 *
 * Problem: Can nums be split into groups of exactly k consecutive numbers?
 *
 * Examples:
 *   [1,2,3,3,4,4,5,6], k=4                  -> true
 *   [3,2,1,2,3,4,3,4,5,9,10,11], k=3        -> true
 *   [1,2,3,4], k=3                          -> false
 *   [1,1,2,2,3,3], k=3                      -> true
 *   [1,2,4,5,6,7], k=3                      -> false
 *
 * Approaches:
 *   1. Sorted counts  ⭐     O(n log n) time, O(n) space   <- go-to
 *   2. Run-start trick       O(n * k) worst time, no sort, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Sorted Counts ⭐ ----------
bool isPossibleDivide(const vector<int>& nums, int k) {
    if (nums.size() % k) return false;
    map<int, int> cnt;                         // ordered: smallest key first
    for (int x : nums) cnt[x]++;
    for (auto& [x, c] : cnt) {
        if (c == 0) continue;
        int need = c;                          // copy: cnt[x] itself drops to 0 below
        for (int j = 0; j < k; j++) {
            auto it = cnt.find(x + j);
            if (it == cnt.end() || it->second < need) return false;
            it->second -= need;                // smallest value must start `need` groups
        }
    }
    return true;
}

// ---------- Approach 2: Run-start Trick ----------
bool isPossibleDivideRunStart(const vector<int>& nums, int k) {
    if (nums.size() % k) return false;
    unordered_map<int, int> cnt;
    for (int x : nums) cnt[x]++;
    for (int x : nums) {
        int s = x;
        while (cnt.count(s - 1) && cnt[s - 1] > 0) s--;   // walk back to the run start
        for (; s <= x; s++) {                  // start groups from the run start up to x
            int c = cnt[s];
            if (c == 0) continue;
            for (int j = 0; j < k; j++) {
                auto it = cnt.find(s + j);
                if (it == cnt.end() || it->second < c) return false;
                it->second -= c;
            }
        }
    }
    return true;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 2, 3, 3, 4, 4, 5, 6}, 4},
                                            {{3, 2, 1, 2, 3, 4, 3, 4, 5, 9, 10, 11}, 3},
                                            {{1, 2, 3, 4}, 3},
                                            {{1, 1, 2, 2, 3, 3}, 3},
                                            {{1, 2, 4, 5, 6, 7}, 3}};
    cout << boolalpha;
    for (auto& [nums, k] : tests) {
        cout << "sorted  : " << isPossibleDivide(nums, k) << "\n";
        cout << "runStart: " << isPossibleDivideRunStart(nums, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - map<int,int> iterates keys in increasing order; modifying values during the loop is safe.
 * - Copy c into `need` before the inner loop: j = 0 zeroes cnt[x], which c aliases.
 * - cnt.find(key) avoids inserting a missing key the way cnt[key] would.
 */
