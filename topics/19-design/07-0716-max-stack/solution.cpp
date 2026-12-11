/*
 * 0716. Max Stack  |  Hard  |  Design  (Premium)
 * Link: https://leetcode.com/problems/max-stack/
 *
 * Problem: Stack with push, pop, top, peekMax, popMax (removes the top-most max).
 *          Calls are only made on a non-empty stack.
 *
 * Examples:
 *   push 5, push 1, push 5, top, popMax, top, peekMax, pop, top
 *     -> [null,null,null,null,5,5,1,5,1,5]
 *   push 1, push 5, push 5, popMax, top, pop, peekMax    (duplicate max)
 *     -> [null,null,null,null,5,5,5,1]
 *   push 3, push 1, push 2, popMax, popMax, top          (max deep in the stack)
 *     -> [null,null,null,null,3,2,1]
 *
 * Approaches:
 *   1. Two stacks (value, max-so-far)         O(n) popMax, O(1) others
 *   2. Stack + max-heap + lazy deletion  ⭐   O(log n) amortized, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Two Stacks (Value, Max-so-far) ----------
class MaxStackTwoStacks {
    vector<pair<int, int>> st;                    // (value, max of this and below)
public:
    void push(int x) { st.push_back({x, st.empty() ? x : max(x, st.back().second)}); }
    int pop() { int v = st.back().first; st.pop_back(); return v; }
    int top() { return st.back().first; }
    int peekMax() { return st.back().second; }
    int popMax() {
        int m = peekMax();
        vector<int> buf;
        while (top() != m) buf.push_back(pop());   // dig down to the top-most max
        pop();
        for (int i = (int)buf.size() - 1; i >= 0; i--) push(buf[i]);   // restore, recomputing maxes
        return m;
    }
};

// ---------- Approach 2: Stack + Max-heap + Lazy Deletion ⭐ ----------
class MaxStack {
    vector<pair<int, int>> st;                    // (value, id) in push order
    priority_queue<pair<int, int>> pq;            // max by value, then by id (= nearer the top)
    unordered_set<int> removed;                   // ids deleted through the other view
    int nextId = 0;
    void cleanStack() { while (removed.count(st.back().second)) { removed.erase(st.back().second); st.pop_back(); } }
    void cleanHeap() { while (removed.count(pq.top().second)) { removed.erase(pq.top().second); pq.pop(); } }
public:
    void push(int x) {
        st.push_back({x, nextId});
        pq.push({x, nextId});
        nextId++;
    }
    int pop() {
        cleanStack();
        auto [v, id] = st.back();
        st.pop_back();
        removed.insert(id);                       // heap copy is skipped later
        return v;
    }
    int top() { cleanStack(); return st.back().first; }
    int peekMax() { cleanHeap(); return pq.top().first; }
    int popMax() {
        cleanHeap();
        auto [v, id] = pq.top();
        pq.pop();
        removed.insert(id);                       // stack copy is skipped later
        return v;
    }
};

// ---------- Driver ----------
template <class S>
void run(const string& label, const vector<string>& ops, const vector<int>& args) {
    S s;
    cout << label << ": [null";                   // ops[0] is the constructor
    for (size_t i = 1; i < ops.size(); i++) {
        cout << ",";
        const string& op = ops[i];
        if (op == "push") { s.push(args[i]); cout << "null"; }
        else if (op == "pop") cout << s.pop();
        else if (op == "top") cout << s.top();
        else if (op == "peekMax") cout << s.peekMax();
        else cout << s.popMax();
    }
    cout << "]\n";
}

int main() {
    vector<pair<vector<string>, vector<int>>> tests = {
        {{"MaxStack", "push", "push", "push", "top", "popMax", "top", "peekMax", "pop", "top"}, {0, 5, 1, 5, 0, 0, 0, 0, 0, 0}},
        {{"MaxStack", "push", "push", "push", "popMax", "top", "pop", "peekMax"}, {0, 1, 5, 5, 0, 0, 0, 0}},
        {{"MaxStack", "push", "push", "push", "popMax", "popMax", "top"}, {0, 3, 1, 2, 0, 0, 0}},
    };
    for (auto& [ops, args] : tests) {
        run<MaxStackTwoStacks>("twoStacks", ops, args);
        run<MaxStack>("heapLazy ", ops, args);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<pair<int,int>> is a max-heap comparing .first, then .second.
 * - unordered_set::count(x) is the idiomatic membership test (0 or 1).
 * - auto [v, id] = st.back(); copies the pair before pop_back() destroys it.
 */
