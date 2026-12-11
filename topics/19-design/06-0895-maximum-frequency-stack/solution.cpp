/*
 * 0895. Maximum Frequency Stack  |  Hard  |  Design
 * Link: https://leetcode.com/problems/maximum-frequency-stack/
 *
 * Problem: push(x); pop() removes and returns the most frequent element,
 *          breaking ties by the most recent push.
 *
 * Examples:
 *   push 5,7,5,7,4,5 then pop x4         -> [null,null,null,null,null,null,null,5,7,5,4]
 *   push 1,1,2 then pop x3               -> [null,null,null,null,1,2,1]
 *   push 4, pop, push 4, push 9, pop, pop -> [null,null,4,null,null,9,4]   (frequency rises again)
 *
 * Approaches:
 *   1. Max-heap of (freq, pushIndex, value)   O(log n) per op, O(n) space
 *   2. Freq map + group stacks  ⭐            O(1) per op, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Max-heap of (freq, pushIndex, value) ----------
class FreqStackHeap {
    priority_queue<tuple<int, int, int>> pq;  // largest freq, then latest push
    unordered_map<int, int> freq;
    int idx = 0;
public:
    void push(int x) { pq.push({++freq[x], idx++, x}); }
    int pop() {
        auto [f, i, x] = pq.top();
        pq.pop();
        freq[x]--;                            // the entry records the count at its push
        return x;
    }
};

// ---------- Approach 2: Freq Map + Group Stacks ⭐ ----------
class FreqStack {
    unordered_map<int, int> freq;
    unordered_map<int, vector<int>> group;    // group[k] = values pushed for their k-th time
    int maxFreq = 0;
public:
    void push(int val) {
        int f = ++freq[val];
        maxFreq = max(maxFreq, f);
        group[f].push_back(val);
    }
    int pop() {
        int x = group[maxFreq].back();
        group[maxFreq].pop_back();
        freq[x]--;                            // x stays in the lower groups
        if (group[maxFreq].empty()) maxFreq--;
        return x;
    }
};

// ---------- Driver ----------
template <class S> string run(const vector<string>& ops, const vector<int>& args) {
    S s;
    string out = "[null";
    for (size_t i = 1; i < ops.size(); i++) {
        if (ops[i] == "push") { s.push(args[i]); out += ",null"; }
        else out += "," + to_string(s.pop());
    }
    return out + "]";
}

int main() {
    vector<pair<vector<string>, vector<int>>> tests = {
        {{"FreqStack", "push", "push", "push", "push", "push", "push", "pop", "pop", "pop", "pop"}, {0, 5, 7, 5, 7, 4, 5, 0, 0, 0, 0}},
        {{"FreqStack", "push", "push", "push", "pop", "pop", "pop"}, {0, 1, 1, 2, 0, 0, 0}},
        {{"FreqStack", "push", "pop", "push", "push", "pop", "pop"}, {0, 4, 0, 4, 9, 0, 0}}};
    for (auto& [ops, args] : tests) {
        cout << "heap  : " << run<FreqStackHeap>(ops, args) << "\n";
        cout << "groups: " << run<FreqStack>(ops, args) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<tuple<...>> is a max-heap comparing tuples left to right.
 * - ++freq[x] inserts 0 for a new key, then increments: handy for counters.
 * - auto [f, i, x] = pq.top(); copies the tuple fields before pop().
 */
