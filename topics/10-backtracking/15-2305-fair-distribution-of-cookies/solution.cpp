/*
 * 2305. Fair Distribution of Cookies  |  Medium  |  Backtracking
 * Link: https://leetcode.com/problems/fair-distribution-of-cookies/
 *
 * Problem: Give every bag (whole) to one of k children; minimise the largest
 *          total any child receives.
 *
 * Examples:
 *   [8,15,10,20,8], k=2            -> 31
 *   [6,1,3,2,2,4,1,2], k=3         -> 7
 *   [5,5,5], k=3                   -> 5
 *   [1,2,3,4,5,6,7,8], k=2         -> 18
 *   [10,1,1,1], k=2                -> 10
 *
 * Approaches:
 *   1. Bitmask DP over subsets          O(k * 3^n) time, O(2^n) space
 *   2. Backtracking with pruning  ⭐    O(k^n) worst, O(k + n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Bitmask DP over Subsets ----------
int distributeCookiesDP(const vector<int>& c, int k) {
    int n = c.size(), full = (1 << n) - 1;
    vector<int> sum(1 << n, 0);
    for (int mask = 1; mask <= full; mask++) {
        int low = __builtin_ctz(mask);              // sum[mask] = sum[mask without lowest bit] + that bag
        sum[mask] = sum[mask & (mask - 1)] + c[low];
    }
    vector<int> dp = sum;                           // one child takes everything in mask
    for (int j = 2; j <= k; j++) {
        vector<int> nd(1 << n, INT_MAX);
        for (int mask = 0; mask <= full; mask++)
            for (int s = mask; ; s = (s - 1) & mask) { // every submask s goes to child j
                nd[mask] = min(nd[mask], max(dp[mask ^ s], sum[s]));
                if (s == 0) break;
            }
        dp = nd;
    }
    return dp[full];
}

// ---------- Approach 2: Backtracking with Pruning ⭐ ----------
void give(const vector<int>& c, int i, vector<int>& kids, int& best) {
    if (i == (int)c.size()) {
        best = min(best, *max_element(kids.begin(), kids.end()));
        return;
    }
    for (int& kid : kids) {
        if (kid + c[i] >= best) {             // can't beat the best answer
            if (kid == 0) break;              // later kids are empty too
            continue;
        }
        bool empty = kid == 0;
        kid += c[i];
        give(c, i + 1, kids, best);
        kid -= c[i];
        if (empty) break;                     // other empty kids = same subtree
    }
}

int distributeCookies(const vector<int>& cookies, int k) {
    vector<int> kids(k, 0);
    int best = INT_MAX;
    give(cookies, 0, kids, best);
    return best;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{8, 15, 10, 20, 8}, 2}, {{6, 1, 3, 2, 2, 4, 1, 2}, 3}, {{5, 5, 5}, 3},
                                            {{1, 2, 3, 4, 5, 6, 7, 8}, 2}, {{10, 1, 1, 1}, 2}};
    for (auto& [c, k] : tests) {
        cout << "submaskDP: " << distributeCookiesDP(c, k) << "\n";
        cout << "backtrack: " << distributeCookies(c, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - for (int s = mask; ; s = (s - 1) & mask) walks all submasks, including 0 (break after it).
 * - __builtin_ctz(mask) gives the index of the lowest set bit (mask must be non-zero).
 * - mask & (mask - 1) clears the lowest set bit.
 * - for (int& kid : kids) iterates by reference so += changes the vector.
 */
