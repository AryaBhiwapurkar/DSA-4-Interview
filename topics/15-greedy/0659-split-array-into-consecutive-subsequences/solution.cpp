/*
 * 0659. Split Array into Consecutive Subsequences  |  Medium  |  Greedy
 * Link: https://leetcode.com/problems/split-array-into-consecutive-subsequences/
 *
 * Problem: Can a sorted array be split into runs of consecutive integers,
 *          each of length >= 3?
 *
 * Examples:
 *   [1,2,3,3,4,5]          -> true
 *   [1,2,3,3,4,4,5,5]      -> true
 *   [1,2,3,4,4,5]          -> false
 *   [1,2,3,4,5,5,6,7]      -> true    (extend-first matters)
 *   [1,2]                  -> false
 *
 * Approaches:
 *   1. Min-heap of run lengths per end value   O(n log n) time, O(n) space
 *   2. count + tails greedy  ⭐                O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Min-heap of Run Lengths per End Value ----------
bool isPossibleHeap(const vector<int>& nums) {
    unordered_map<int, priority_queue<int, vector<int>, greater<int>>> ends;   // end value -> run lengths
    for (int x : nums) {
        int len = 1;
        auto it = ends.find(x - 1);
        if (it != ends.end() && !it->second.empty()) {
            len = it->second.top() + 1;        // extend the shortest run
            it->second.pop();
        }
        ends[x].push(len);
    }
    for (auto& [v, pq] : ends)
        if (!pq.empty() && pq.top() < 3) return false;
    return true;
}

// ---------- Approach 2: count + tails Greedy ⭐ ----------
bool isPossible(const vector<int>& nums) {
    unordered_map<int, int> cnt, tails;        // tails[v] = runs currently ending at v
    for (int x : nums) cnt[x]++;
    for (int x : nums) {
        if (cnt[x] == 0) continue;             // already used by an earlier run
        cnt[x]--;
        if (tails[x - 1] > 0) {                // extend first: never worse
            tails[x - 1]--;
            tails[x]++;
        } else if (cnt[x + 1] > 0 && cnt[x + 2] > 0) {
            cnt[x + 1]--, cnt[x + 2]--;        // start a full run of 3 now
            tails[x + 2]++;
        } else {
            return false;
        }
    }
    return true;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{1, 2, 3, 3, 4, 5}, {1, 2, 3, 3, 4, 4, 5, 5}, {1, 2, 3, 4, 4, 5}, {1, 2, 3, 4, 5, 5, 6, 7}, {1, 2}};
    cout << boolalpha;
    for (auto& t : tests) {
        cout << "heap : " << isPossibleHeap(t) << "\n";
        cout << "tails: " << isPossible(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - unordered_map<int, priority_queue<...>> gives one min-heap per key, created on first ends[x].
 * - find() before reading avoids inserting empty heaps for every x - 1.
 * - cnt[x + 1]-- , cnt[x + 2]--; the comma operator runs both in one statement.
 */
