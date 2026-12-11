/*
 * 0460. LFU Cache  |  Hard  |  Design
 * Link: https://leetcode.com/problems/lfu-cache/
 *
 * Problem: Cache with get/put; when full, evict the least frequently used key,
 *          ties broken by least recently used. get and put both count as a use.
 *
 * Examples:
 *   cap 2: put(1,1) put(2,2) get(1) put(3,3) get(2) get(3) put(4,4) get(1) get(3) get(4)
 *     -> [null,null,null,1,null,-1,3,null,-1,3,4]
 *   cap 0: put(0,0) get(0)                                  (zero capacity)
 *     -> [null,null,-1]
 *   cap 2: put(1,1) put(2,2) put(1,10) put(3,3) get(2) get(1)   (update counts as a use)
 *     -> [null,null,null,null,null,-1,10]
 *
 * Approaches:
 *   1. Map + counter + timestamp, scan on evict      O(n) put when full
 *   2. Frequency buckets of LRU lists  ⭐            O(1) per op, O(cap) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Map + Use Counter + Timestamp, Scan on Evict ----------
class LFUCacheScan {
    struct Entry { int val, freq, last; };
    unordered_map<int, Entry> m;
    int cap, clock = 0;
public:
    LFUCacheScan(int capacity) : cap(capacity) {}
    int get(int key) {
        auto it = m.find(key);
        if (it == m.end()) return -1;
        it->second.freq++;
        it->second.last = clock++;
        return it->second.val;
    }
    void put(int key, int value) {
        if (cap == 0) return;
        auto it = m.find(key);
        if (it != m.end()) { it->second.val = value; it->second.freq++; it->second.last = clock++; return; }
        if ((int)m.size() == cap) {
            auto victim = m.begin();
            for (auto e = m.begin(); e != m.end(); ++e)   // smallest (freq, last)
                if (make_pair(e->second.freq, e->second.last) < make_pair(victim->second.freq, victim->second.last)) victim = e;
            m.erase(victim);
        }
        m[key] = {value, 1, clock++};
    }
};

// ---------- Approach 2: Frequency Buckets of LRU Lists ⭐ ----------
class LFUCache {
    struct Node { int val, freq; list<int>::iterator pos; };
    unordered_map<int, Node> nodes;               // key -> value, freq, position in its bucket
    unordered_map<int, list<int>> buckets;        // freq -> keys, most recent at front
    int cap, minFreq = 0;

    void touch(int key) {                         // one more use: move to bucket freq + 1
        Node& n = nodes[key];
        auto& b = buckets[n.freq];
        b.erase(n.pos);
        if (b.empty()) {
            buckets.erase(n.freq);
            if (minFreq == n.freq) minFreq++;     // the only way minFreq rises
        }
        n.freq++;
        buckets[n.freq].push_front(key);
        n.pos = buckets[n.freq].begin();
    }
public:
    LFUCache(int capacity) : cap(capacity) {}
    int get(int key) {
        if (!nodes.count(key)) return -1;
        touch(key);
        return nodes[key].val;
    }
    void put(int key, int value) {
        if (cap == 0) return;
        if (nodes.count(key)) { nodes[key].val = value; touch(key); return; }   // update: never evict
        if ((int)nodes.size() == cap) {
            auto& b = buckets[minFreq];
            int victim = b.back();                // least recent in the least frequent bucket
            b.pop_back();
            if (b.empty()) buckets.erase(minFreq);
            nodes.erase(victim);
        }
        buckets[1].push_front(key);
        nodes[key] = {value, 1, buckets[1].begin()};
        minFreq = 1;                              // a brand-new key always has freq 1
    }
};

// ---------- Driver ----------
template <class C>
void run(const string& label, const vector<string>& ops, const vector<vector<int>>& args) {
    C c(args[0][0]);
    cout << label << ": [null";                   // ops[0] is the constructor
    for (size_t i = 1; i < ops.size(); i++) {
        cout << ",";
        if (ops[i] == "put") { c.put(args[i][0], args[i][1]); cout << "null"; }
        else cout << c.get(args[i][0]);
    }
    cout << "]\n";
}

int main() {
    vector<pair<vector<string>, vector<vector<int>>>> tests = {
        {{"LFUCache", "put", "put", "get", "put", "get", "get", "put", "get", "get", "get"},
         {{2}, {1, 1}, {2, 2}, {1}, {3, 3}, {2}, {3}, {4, 4}, {1}, {3}, {4}}},
        {{"LFUCache", "put", "get"}, {{0}, {0, 0}, {0}}},
        {{"LFUCache", "put", "put", "put", "put", "get", "get"}, {{2}, {1, 1}, {2, 2}, {1, 10}, {3, 3}, {2}, {1}}},
    };
    for (auto& [ops, args] : tests) {
        run<LFUCacheScan>("scan   ", ops, args);
        run<LFUCache>("buckets", ops, args);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - list<int>::iterator stays valid until that element is erased, so it can live in the map.
 * - make_pair(a, b) < make_pair(c, d) compares lexicographically: freq first, then recency.
 * - Node& n = nodes[key]; holds a reference; unordered_map references survive inserts (only iterators may not).
 * - push_front + begin() gives the iterator of the element just inserted.
 */
