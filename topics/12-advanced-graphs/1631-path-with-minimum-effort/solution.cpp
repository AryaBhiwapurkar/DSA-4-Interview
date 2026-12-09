/*
 * 1631. Path With Minimum Effort  |  Medium  |  Advanced Graphs
 * Link: https://leetcode.com/problems/path-with-minimum-effort/
 *
 * Problem: Min over paths (top-left -> bottom-right) of the max |height step|.
 *
 * Examples:
 *   [[1,2,2],[3,8,2],[5,3,5]]                                             -> 2
 *   [[1,2,3],[3,8,4],[5,3,5]]                                             -> 1
 *   [[1,2,1,1,1],[1,2,1,2,1],[1,2,1,2,1],[1,2,1,2,1],[1,1,1,2,1]]         -> 0
 *   [[5]]                                                                 -> 0
 *   [[1,10],[2,3]]                                                        -> 1
 *
 * Approaches:
 *   1. Binary search on effort + BFS   O(mn log H) time, O(mn) space
 *   2. Dijkstra (minimax)  ⭐          O(mn log mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: Binary Search on Effort + BFS ----------
bool connects(const Grid& h, int limit) {     // can we cross using steps <= limit?
    int m = h.size(), n = h[0].size();
    vector<vector<bool>> seen(m, vector<bool>(n, false));
    queue<pair<int, int>> q;
    q.push({0, 0});
    seen[0][0] = true;
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        if (r == m - 1 && c == n - 1) return true;
        for (int k = 0; k < 4; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (nr < 0 || nc < 0 || nr >= m || nc >= n || seen[nr][nc]) continue;
            if (abs(h[nr][nc] - h[r][c]) > limit) continue;
            seen[nr][nc] = true;
            q.push({nr, nc});
        }
    }
    return false;
}

int minimumEffortPathBinary(const Grid& h) {
    int lo = 0, hi = 1000000;
    while (lo < hi) {                          // smallest limit that connects the corners
        int mid = lo + (hi - lo) / 2;
        if (connects(h, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// ---------- Approach 2: Dijkstra (Minimax) ⭐ ----------
int minimumEffortPath(const Grid& heights) {
    int m = heights.size(), n = heights[0].size();
    vector<vector<int>> best(m, vector<int>(n, INT_MAX));
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;   // (effort, r, c)
    best[0][0] = 0;
    pq.push({0, 0, 0});
    while (!pq.empty()) {
        auto [e, r, c] = pq.top();
        pq.pop();
        if (r == m - 1 && c == n - 1) return e;   // first pop of the target is optimal
        if (e > best[r][c]) continue;              // stale heap entry
        for (int k = 0; k < 4; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
            int ne = max(e, abs(heights[nr][nc] - heights[r][c]));   // max, not +
            if (ne < best[nr][nc]) {
                best[nr][nc] = ne;
                pq.push({ne, nr, nc});
            }
        }
    }
    return 0;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 2, 2}, {3, 8, 2}, {5, 3, 5}},
                          {{1, 2, 3}, {3, 8, 4}, {5, 3, 5}},
                          {{1, 2, 1, 1, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 1, 1, 2, 1}},
                          {{5}},
                          {{1, 10}, {2, 3}}};
    for (auto& g : tests) {
        cout << "binary  : " << minimumEffortPathBinary(g) << "\n";
        cout << "dijkstra: " << minimumEffortPath(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - tuple<int,int,int> + greater<> = min-heap by effort.
 * - if (e > best[r][c]) continue; skips outdated heap entries (lazy Dijkstra).
 * - Binary search "smallest feasible": hi = mid on success, lo = mid + 1 on failure.
 */
