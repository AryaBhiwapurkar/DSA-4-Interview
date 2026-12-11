/*
 * 0432. All O`one Data Structure  |  Hard  |  Design
 * Link: https://leetcode.com/problems/all-oone-data-structure/
 *
 * Problem: String counts with inc(key), dec(key) (key exists; removed at 0),
 *          getMaxKey(), getMinKey() ("" when empty), all O(1).
 *
 * Examples:
 *   inc hello, inc hello, getMax, getMin, inc leet, getMax, getMin
 *     -> [null,null,null,"hello","hello",null,"hello","leet"]
 *   inc a, inc b, inc b, dec b, dec b, getMax, getMin, dec a, getMax
 *     -> [null,null,null,null,null,null,"a","a",null,""]
 *   inc x, inc y, inc y, inc z x3, getMax, getMin, dec z x3, getMax, getMin
 *     -> [null,null,null,null,null,null,null,"z","x",null,null,null,"y","x"]
 *
 * Approaches:
 *   1. Count map + scan                     O(1) inc/dec, O(n) getters
 *   2. Doubly linked list of buckets  ⭐    O(1) everything, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Count Map + Scan ----------
class AllOneScan {
    unordered_map<string, int> cnt;
public:
    void inc(const string& k) { cnt[k]++; }
    void dec(const string& k) { if (--cnt[k] == 0) cnt.erase(k); }
    string getMaxKey() {
        string best; int bc = 0;
        for (auto& [k, c] : cnt) if (c > bc) { bc = c; best = k; }
        return best;
    }
    string getMinKey() {
        string best; int bc = INT_MAX;
        for (auto& [k, c] : cnt) if (c < bc) { bc = c; best = k; }
        return best;
    }
};

// ---------- Approach 2: Doubly Linked List of Buckets ⭐ ----------
class AllOne {
    using Bucket = pair<int, unordered_set<string>>;   // (count, keys)
    list<Bucket> buckets;                              // ascending count
    unordered_map<string, list<Bucket>::iterator> where;
public:
    void inc(const string& key) {
        auto f = where.find(key);
        if (f == where.end()) {                        // new key: count 1 at the front
            if (buckets.empty() || buckets.front().first != 1) buckets.push_front({1, {}});
            buckets.front().second.insert(key);
            where[key] = buckets.begin();
            return;
        }
        auto cur = f->second, nxt = next(cur);
        if (nxt == buckets.end() || nxt->first != cur->first + 1)
            nxt = buckets.insert(nxt, {cur->first + 1, {}});   // new bucket right after cur
        nxt->second.insert(key);
        where[key] = nxt;
        cur->second.erase(key);
        if (cur->second.empty()) buckets.erase(cur);   // remove only after linking the neighbour
    }
    void dec(const string& key) {
        auto cur = where[key];
        if (cur->first == 1) {
            where.erase(key);                          // count hits 0: key disappears
        } else {
            auto prv = cur;
            if (cur == buckets.begin() || prev(cur)->first != cur->first - 1)
                prv = buckets.insert(cur, {cur->first - 1, {}});   // new bucket right before cur
            else
                prv = prev(cur);
            prv->second.insert(key);
            where[key] = prv;
        }
        cur->second.erase(key);
        if (cur->second.empty()) buckets.erase(cur);
    }
    string getMaxKey() { return buckets.empty() ? "" : *buckets.back().second.begin(); }
    string getMinKey() { return buckets.empty() ? "" : *buckets.front().second.begin(); }
};

// ---------- Driver ----------
template <class A> string run(const vector<string>& ops, const vector<string>& args) {
    A a;
    string out = "[null";
    for (size_t i = 1; i < ops.size(); i++) {
        if (ops[i] == "inc") { a.inc(args[i]); out += ",null"; }
        else if (ops[i] == "dec") { a.dec(args[i]); out += ",null"; }
        else out += ",\"" + (ops[i] == "getMaxKey" ? a.getMaxKey() : a.getMinKey()) + "\"";
    }
    return out + "]";
}

int main() {
    vector<pair<vector<string>, vector<string>>> tests = {
        {{"AllOne", "inc", "inc", "getMaxKey", "getMinKey", "inc", "getMaxKey", "getMinKey"},
         {"", "hello", "hello", "", "", "leet", "", ""}},
        {{"AllOne", "inc", "inc", "inc", "dec", "dec", "getMaxKey", "getMinKey", "dec", "getMaxKey"},
         {"", "a", "b", "b", "b", "b", "", "", "a", ""}},
        {{"AllOne", "inc", "inc", "inc", "inc", "inc", "inc", "getMaxKey", "getMinKey", "dec", "dec", "dec", "getMaxKey", "getMinKey"},
         {"", "x", "y", "y", "z", "z", "z", "", "", "z", "z", "z", "", ""}}};
    for (auto& [ops, args] : tests) {
        cout << "scan   : " << run<AllOneScan>(ops, args) << "\n";
        cout << "buckets: " << run<AllOne>(ops, args) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - std::list iterators stay valid when other nodes are inserted or erased, so the map can store them.
 * - buckets.insert(pos, value) inserts before pos and returns an iterator to the new node.
 * - next(it) / prev(it) step a bidirectional iterator without modifying it.
 * - *set.begin() picks an arbitrary element of an unordered_set.
 */
