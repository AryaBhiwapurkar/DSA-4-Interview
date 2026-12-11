/*
 * 0773. Sliding Puzzle  |  Hard  |  Graphs
 * Link: https://leetcode.com/problems/sliding-puzzle/
 *
 * Problem: 2x3 board with tiles 1-5 and blank 0; min swaps of the blank with an
 *          adjacent tile to reach [[1,2,3],[4,5,0]], or -1.
 *
 * Examples:
 *   [[1,2,3],[4,0,5]]   -> 1
 *   [[1,2,3],[5,4,0]]   -> -1
 *   [[4,1,2],[5,0,3]]   -> 5
 *   [[1,2,3],[4,5,0]]   -> 0
 *   [[3,2,4],[1,5,0]]   -> 14
 *
 * Approaches:
 *   1. BFS on string states  ⭐          O(6! * 6) time, O(6!) space   <- go-to
 *   2. A* with Manhattan heuristic       O(6! log 6!) time, O(6!) space
 */

#include <bits/stdc++.h>
using namespace std;

using Board = vector<vector<int>>;
const string GOAL = "123450";
const vector<vector<int>> ADJ = {{1, 3}, {0, 2, 4}, {1, 5}, {0, 4}, {1, 3, 5}, {2, 4}};   // index -> neighbours

string encode(const Board& b) {
    string s;
    for (auto& row : b)
        for (int v : row) s += char('0' + v);
    return s;
}

// ---------- Approach 1: BFS on String States ⭐ ----------
int slidingPuzzle(const Board& board) {
    string start = encode(board);
    unordered_set<string> seen{start};
    queue<pair<string, int>> q;
    q.push({start, 0});
    while (!q.empty()) {
        auto [s, d] = q.front();
        q.pop();
        if (s == GOAL) return d;
        int z = s.find('0');
        for (int nb : ADJ[z]) {
            string t = s;
            swap(t[z], t[nb]);                    // slide that tile into the blank
            if (seen.insert(t).second) q.push({t, d + 1});
        }
    }
    return -1;                                    // goal unreachable (odd permutation)
}

// ---------- Approach 2: A* with Manhattan Heuristic ----------
int manhattan(const string& s) {
    int h = 0;
    for (int i = 0; i < 6; i++) {
        if (s[i] == '0') continue;
        int g = s[i] - '1';                       // goal index of this tile
        h += abs(i / 3 - g / 3) + abs(i % 3 - g % 3);
    }
    return h;
}

int slidingPuzzleAStar(const Board& board) {
    string start = encode(board);
    unordered_map<string, int> best{{start, 0}};
    priority_queue<tuple<int, int, string>, vector<tuple<int, int, string>>, greater<>> pq;   // (f, g, state)
    pq.push({manhattan(start), 0, start});
    while (!pq.empty()) {
        auto [f, g, s] = pq.top();
        pq.pop();
        if (s == GOAL) return g;                  // admissible heuristic: first pop is optimal
        if (g > best[s]) continue;                // stale entry
        int z = s.find('0');
        for (int nb : ADJ[z]) {
            string t = s;
            swap(t[z], t[nb]);
            auto it = best.find(t);
            if (it == best.end() || g + 1 < it->second) {
                best[t] = g + 1;
                pq.push({g + 1 + manhattan(t), g + 1, t});
            }
        }
    }
    return -1;
}

// ---------- Driver ----------
int main() {
    vector<Board> tests = {{{1, 2, 3}, {4, 0, 5}}, {{1, 2, 3}, {5, 4, 0}}, {{4, 1, 2}, {5, 0, 3}}, {{1, 2, 3}, {4, 5, 0}}, {{3, 2, 4}, {1, 5, 0}}};
    for (auto& b : tests) {
        cout << "bfs  : " << slidingPuzzle(b) << "\n";
        cout << "astar: " << slidingPuzzleAStar(b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - seen.insert(t).second is true only if t was new: test and mark in one call.
 * - s.find('0') returns the blank's index in the encoded board.
 * - priority_queue of tuple<int,int,string> with greater<> = min-heap ordered by f, then g.
 */
