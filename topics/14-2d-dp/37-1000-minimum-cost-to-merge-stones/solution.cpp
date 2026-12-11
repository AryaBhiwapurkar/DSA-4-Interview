/*
 * 1000. Minimum Cost to Merge Stones  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/minimum-cost-to-merge-stones/
 *
 * Problem: Merge exactly k consecutive piles at a time (cost = their sum) until
 *          one pile remains. Min total cost, or -1 if impossible.
 *
 * Examples:
 *   [3,2,4,1], k=2     -> 20
 *   [3,2,4,1], k=3     -> -1
 *   [3,5,1,2,6], k=3   -> 25
 *   [6,4,4,6], k=2     -> 40
 *   [7], k=3           -> 0
 *
 * Approaches:
 *   1. 3-D memo on (i, j, piles)      O(n^3 * k) time, O(n^2 * k) space
 *   2. 2-D interval DP  ⭐            O(n^3 / k) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = INT_MAX / 2;

// ---------- Approach 1: 3-D Memo on (i, j, piles) ----------
int mergeStonesMemo(const vector<int>& stones, int k) {
    int n = stones.size();
    vector<int> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + stones[i];
    vector<vector<vector<int>>> memo(n, vector<vector<int>>(n, vector<int>(k + 1, -1)));
    function<int(int, int, int)> f = [&](int i, int j, int p) -> int {
        int len = j - i + 1;
        if (p > len || (len - p) % (k - 1) != 0) return INF;   // can't reach exactly p piles
        if (i == j) return 0;                                   // here p == 1
        int& m = memo[i][j][p];
        if (m != -1) return m;
        if (p == 1) {
            int sub = f(i, j, k);
            return m = sub >= INF ? INF : sub + pre[j + 1] - pre[i];   // final merge of k piles
        }
        int best = INF;
        for (int mid = i; mid < j; mid++) {                     // left part becomes 1 pile
            int a = f(i, mid, 1), b = f(mid + 1, j, p - 1);
            if (a < INF && b < INF) best = min(best, a + b);
        }
        return m = best;
    };
    int r = f(0, n - 1, 1);
    return r >= INF ? -1 : r;
}

// ---------- Approach 2: 2-D Interval DP ⭐ ----------
int mergeStones(const vector<int>& stones, int k) {
    int n = stones.size();
    if ((n - 1) % (k - 1) != 0) return -1;                      // piles drop by k-1 per merge
    vector<int> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + stones[i];
    vector<vector<int>> dp(n, vector<int>(n, 0));               // shorter than k: no merge possible
    for (int len = k; len <= n; len++)
        for (int i = 0; i + len <= n; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;
            for (int mid = i; mid < j; mid += k - 1)            // left part collapses to one pile
                dp[i][j] = min(dp[i][j], dp[i][mid] + dp[mid + 1][j]);
            if ((j - i) % (k - 1) == 0) dp[i][j] += pre[j + 1] - pre[i];   // range ends as one pile
        }
    return dp[0][n - 1];
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {
        {{3, 2, 4, 1}, 2}, {{3, 2, 4, 1}, 3}, {{3, 5, 1, 2, 6}, 3}, {{6, 4, 4, 6}, 2}, {{7}, 3}};
    for (auto& [s, k] : tests) {
        cout << "memo3d: " << mergeStonesMemo(s, k) << "\n";
        cout << "dp2d  : " << mergeStones(s, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - INF = INT_MAX / 2 leaves headroom so INF + small never overflows.
 * - int& m = memo[i][j][p]; then `return m = value;` stores and returns in one line.
 * - for (mid = i; mid < j; mid += k - 1) steps the split so the left part is one pile.
 */
