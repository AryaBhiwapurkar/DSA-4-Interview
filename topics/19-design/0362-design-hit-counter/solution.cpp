/*
 * 0362. Design Hit Counter  |  Medium  |  Design  (Premium)
 * Link: https://leetcode.com/problems/design-hit-counter/
 *
 * Problem: hit(t) records a hit; getHits(t) counts hits in (t - 300, t].
 *          Timestamps never decrease.
 *
 * Examples:
 *   hit 1, hit 2, hit 3, getHits 4, hit 300, getHits 300, getHits 301
 *     -> [null,null,null,null,3,null,4,3]
 *   hit 1, hit 1, hit 1, getHits 300, getHits 301        (same second, window edge)
 *     -> [null,null,null,null,3,0]
 *   getHits 5, hit 600, getHits 899, getHits 900         (empty, then big jump)
 *     -> [null,0,null,1,0]
 *
 * Approaches:
 *   1. Queue of timestamps  ⭐   O(1) amortized per call, O(window hits) space   <- go-to
 *   2. 300 ring buckets          O(1) hit, O(300) getHits, O(300) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Queue of Timestamps ⭐ ----------
class HitCounter {
    queue<int> q;
public:
    void hit(int t) { q.push(t); }
    int getHits(int t) {
        while (!q.empty() && q.front() <= t - 300) q.pop();   // exactly 300 s old = expired
        return q.size();
    }
};

// ---------- Approach 2: 300 Ring Buckets ----------
class HitCounterBuckets {
    array<int, 300> times{}, counts{};
public:
    void hit(int t) {
        int i = t % 300;
        if (times[i] != t) { times[i] = t; counts[i] = 0; }   // slot held an old second: reset
        counts[i]++;
    }
    int getHits(int t) {
        int total = 0;
        for (int i = 0; i < 300; i++)
            if (t - times[i] < 300) total += counts[i];
        return total;
    }
};

// ---------- Driver ----------
template <class H>
void run(const string& label, const vector<string>& ops, const vector<int>& args) {
    H h;
    cout << label << ": [null";                // ops[0] is the constructor
    for (size_t i = 1; i < ops.size(); i++) {
        cout << ",";
        if (ops[i] == "hit") { h.hit(args[i]); cout << "null"; }
        else cout << h.getHits(args[i]);
    }
    cout << "]\n";
}

int main() {
    vector<pair<vector<string>, vector<int>>> tests = {
        {{"HitCounter", "hit", "hit", "hit", "getHits", "hit", "getHits", "getHits"}, {0, 1, 2, 3, 4, 300, 300, 301}},
        {{"HitCounter", "hit", "hit", "hit", "getHits", "getHits"}, {0, 1, 1, 1, 300, 301}},
        {{"HitCounter", "getHits", "hit", "getHits", "getHits"}, {0, 5, 600, 899, 900}},
    };
    for (auto& [ops, args] : tests) {
        run<HitCounter>("queue  ", ops, args);
        run<HitCounterBuckets>("buckets", ops, args);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - array<int, 300> a{}; value-initialises every slot to 0.
 * - Declaring two arrays in one line: array<int,300> times{}, counts{};
 * - queue::size() returns size_t; returning it from an int function converts implicitly.
 */
