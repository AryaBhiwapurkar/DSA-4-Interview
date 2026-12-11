/*
 * 0546. Remove Boxes  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/remove-boxes/
 *
 * Problem: Removing k adjacent boxes of one colour scores k*k. Max total score
 *          to empty the row.
 *
 * Examples:
 *   [1,3,2,2,2,3,4,3,1]   -> 23
 *   [1,1,1]               -> 9
 *   [1]                   -> 1
 *   [1,2,1]               -> 5
 *   [1,2,1,2,1]           -> 11
 *
 * Approaches:
 *   1. Brute force over board states (memo on the row)   exponential
 *   2. 3-D memo dp(i, j, k)  ⭐                          O(n^4) time, O(n^3) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Brute Force over Board States ----------
int removeBoxesBrute(const vector<int>& boxes) {
    map<vector<int>, int> memo;
    function<int(const vector<int>&)> go = [&](const vector<int>& b) -> int {
        if (b.empty()) return 0;
        auto it = memo.find(b);
        if (it != memo.end()) return it->second;
        int best = 0;
        for (size_t i = 0; i < b.size();) {                     // remove each maximal run
            size_t j = i;
            while (j < b.size() && b[j] == b[i]) j++;
            vector<int> rest(b.begin(), b.begin() + i);
            rest.insert(rest.end(), b.begin() + j, b.end());
            int len = j - i;
            best = max(best, len * len + go(rest));
            i = j;
        }
        return memo[b] = best;
    };
    return go(boxes);
}

// ---------- Approach 2: 3-D Memo dp(i, j, k) ⭐ ----------
int removeBoxes(const vector<int>& boxes) {
    int n = boxes.size();
    vector<int> memo(n * n * n, 0);            // 0 = not computed (every real answer is >= 1)
    function<int(int, int, int)> dp = [&](int i, int j, int k) -> int {
        if (i > j) return 0;
        int& m = memo[(i * n + j) * n + k];    // key on the ORIGINAL (i, k)
        if (m) return m;
        int a = i, glued = k;
        while (a + 1 <= j && boxes[a + 1] == boxes[a]) { a++; glued++; }   // absorb the equal run
        int res = (glued + 1) * (glued + 1) + dp(a + 1, j, 0);              // remove box a with its friends now
        for (int mid = a + 1; mid <= j; mid++)
            if (boxes[mid] == boxes[a])                                     // clear a+1..mid-1, join box mid
                res = max(res, dp(a + 1, mid - 1, 0) + dp(mid, j, glued + 1));
        return m = res;
    };
    return dp(0, n - 1, 0);
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{1, 3, 2, 2, 2, 3, 4, 3, 1}, {1, 1, 1}, {1}, {1, 2, 1}, {1, 2, 1, 2, 1}};
    for (auto& b : tests) {
        cout << "brute: " << removeBoxesBrute(b) << "\n";
        cout << "dp3d : " << removeBoxes(b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - map<vector<int>, int> works as a memo because vectors compare lexicographically.
 * - One flat vector of n^3 ints lives on the heap; a 100^3 local array would overflow the stack.
 * - int& m = memo[...]; then `return m = res;` caches and returns in one statement.
 */
