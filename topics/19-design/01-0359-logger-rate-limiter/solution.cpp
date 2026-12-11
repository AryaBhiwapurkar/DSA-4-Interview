/*
 * 0359. Logger Rate Limiter  |  Easy  |  Design  (Premium)
 * Link: https://leetcode.com/problems/logger-rate-limiter/
 *
 * Problem: shouldPrintMessage(t, msg) is true iff msg wasn't printed in the
 *          last 10 seconds (printable again at t + 10). Timestamps are non-decreasing.
 *
 * Examples:
 *   (1,foo) (2,bar) (3,foo) (8,bar) (10,foo) (11,foo)
 *     -> [null,true,true,false,false,false,true]
 *   (0,a) (0,a) (9,a) (10,a) (19,a) (20,a)              (same timestamp, exact gaps)
 *     -> [null,true,false,false,true,false,true]
 *
 * Approaches:
 *   1. Queue + set of recent messages     O(1) amortized, O(recent) space
 *   2. Hash map of next allowed time  ⭐  O(1) per call, O(m) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Queue + Set of Recent Messages ----------
class LoggerQueue {
    queue<pair<int, string>> q;               // printed in the last 10 seconds
    unordered_set<string> recent;
public:
    bool shouldPrintMessage(int t, const string& msg) {
        while (!q.empty() && q.front().first <= t - 10) {   // expired: printed 10+ seconds ago
            recent.erase(q.front().second);
            q.pop();
        }
        if (recent.count(msg)) return false;
        q.push({t, msg});
        recent.insert(msg);
        return true;
    }
};

// ---------- Approach 2: Hash Map of Next Allowed Time ⭐ ----------
class Logger {
    unordered_map<string, int> nextOk;
public:
    bool shouldPrintMessage(int timestamp, const string& message) {
        auto it = nextOk.find(message);
        if (it != nextOk.end() && timestamp < it->second) return false;   // blocked calls change nothing
        nextOk[message] = timestamp + 10;
        return true;
    }
};

// ---------- Driver ----------
template <class L> string run(const vector<pair<int, string>>& calls) {
    L lg;
    string s = "[null";
    for (auto& [t, m] : calls) s += lg.shouldPrintMessage(t, m) ? ",true" : ",false";
    return s + "]";
}

int main() {
    vector<vector<pair<int, string>>> tests = {
        {{1, "foo"}, {2, "bar"}, {3, "foo"}, {8, "bar"}, {10, "foo"}, {11, "foo"}},
        {{0, "a"}, {0, "a"}, {9, "a"}, {10, "a"}, {19, "a"}, {20, "a"}}};
    for (auto& c : tests) {
        cout << "queueSet: " << run<LoggerQueue>(c) << "\n";
        cout << "hashMap : " << run<Logger>(c) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - map.find(key) checks presence without inserting (operator[] would insert a default).
 * - template <class L> lets one driver run both classes.
 * - auto& [t, m] : calls unpacks each (timestamp, message) pair.
 */
