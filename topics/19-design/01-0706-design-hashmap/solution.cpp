/*
 * 0706. Design HashMap  |  Easy  |  Design
 * Link: https://leetcode.com/problems/design-hashmap/
 *
 * Problem: Build put/get/remove for int keys without a built-in hash table.
 *          get returns -1 for a missing key.
 *
 * Examples:
 *   put(1,1), put(2,2), get(1), get(3), put(2,1), get(2), remove(2), get(2)
 *     -> [null,null,null,1,-1,null,1,null,-1]
 *   put(5,50), put(1014,7), get(1014), remove(5), get(5), get(1014)   (5 and 1014 collide mod 1009)
 *     -> [null,null,null,7,null,-1,7]
 *
 * Approaches:
 *   1. Direct-address array      O(1) per op, O(U) space
 *   2. Separate chaining  ⭐     O(1) average per op, O(B + n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Direct-address Array ----------
class MyHashMapArray {
    vector<int> data = vector<int>(1000001, -1);   // -1 = empty (values are >= 0)
public:
    void put(int key, int value) { data[key] = value; }
    int get(int key) { return data[key]; }
    void remove(int key) { data[key] = -1; }
};

// ---------- Approach 2: Separate Chaining ⭐ ----------
class MyHashMap {
    static const int B = 1009;                     // prime bucket count
    vector<list<pair<int, int>>> buckets = vector<list<pair<int, int>>>(B);
public:
    void put(int key, int value) {
        auto& b = buckets[key % B];
        for (auto& [k, v] : b)
            if (k == key) { v = value; return; }   // overwrite, never duplicate
        b.push_back({key, value});
    }
    int get(int key) {
        for (auto& [k, v] : buckets[key % B])
            if (k == key) return v;
        return -1;
    }
    void remove(int key) {
        auto& b = buckets[key % B];
        for (auto it = b.begin(); it != b.end(); ++it)
            if (it->first == key) { b.erase(it); return; }   // stop right after erase
    }
};

// ---------- Driver ----------
template <class M>
void run(const string& label, const vector<string>& ops, const vector<vector<int>>& args) {
    M m;
    cout << label << ": [null";                     // ops[0] is the constructor
    for (size_t i = 1; i < ops.size(); i++) {
        cout << ",";
        if (ops[i] == "put") { m.put(args[i][0], args[i][1]); cout << "null"; }
        else if (ops[i] == "get") cout << m.get(args[i][0]);
        else { m.remove(args[i][0]); cout << "null"; }
    }
    cout << "]\n";
}

int main() {
    vector<pair<vector<string>, vector<vector<int>>>> tests = {
        {{"MyHashMap", "put", "put", "get", "get", "put", "get", "remove", "get"},
         {{}, {1, 1}, {2, 2}, {1}, {3}, {2, 1}, {2}, {2}, {2}}},
        {{"MyHashMap", "put", "put", "get", "remove", "get", "get"},
         {{}, {5, 50}, {1014, 7}, {1014}, {5}, {5}, {1014}}},
    };
    for (auto& [ops, args] : tests) {
        run<MyHashMapArray>("array   ", ops, args);
        run<MyHashMap>("chaining", ops, args);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - static const int B inside a class gives a compile-time member constant.
 * - Default member initialiser: vector<T> v = vector<T>(n); (braces would mean an initializer list).
 * - for (auto& [k, v] : bucket) binds by reference, so v = value writes into the list.
 * - list::erase(it) invalidates it: return (or use the returned iterator) immediately.
 */
