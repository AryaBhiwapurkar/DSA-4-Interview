/*
 * 0232. Implement Queue using Stacks  |  Easy  |  Stack
 * Link: https://leetcode.com/problems/implement-queue-using-stacks/
 *
 * Problem: FIFO queue (push, pop, peek, empty) using only stack operations.
 *          pop/peek are only called on a non-empty queue.
 *
 * Examples:
 *   push 1, push 2, peek, pop, empty                      -> [null,null,null,1,1,false]
 *   push 1, push 2, pop, push 3, pop, pop, empty          -> [null,null,null,1,null,2,3,true]
 *
 * Approaches:
 *   1. One stack kept in queue order   O(n) push, O(1) pop/peek, O(n) space
 *   2. Inbox / outbox stacks  ⭐       amortized O(1) per op, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: One Stack Kept in Queue Order ----------
class MyQueueCopy {
    stack<int> st, tmp;                        // st's top is always the front
public:
    void push(int x) {
        while (!st.empty()) { tmp.push(st.top()); st.pop(); }
        st.push(x);
        while (!tmp.empty()) { st.push(tmp.top()); tmp.pop(); }
    }
    int pop() { int v = st.top(); st.pop(); return v; }
    int peek() { return st.top(); }
    bool empty() { return st.empty(); }
};

// ---------- Approach 2: Inbox / Outbox Stacks ⭐ ----------
class MyQueue {
    stack<int> in, out;
    void pour() {                              // only when out is empty, or FIFO breaks
        if (out.empty())
            while (!in.empty()) { out.push(in.top()); in.pop(); }
    }
public:
    void push(int x) { in.push(x); }
    int pop() { pour(); int v = out.top(); out.pop(); return v; }
    int peek() { pour(); return out.top(); }
    bool empty() { return in.empty() && out.empty(); }
};

// ---------- Driver ----------
template <class Q> string run(const vector<string>& ops, const vector<int>& args) {
    Q q;                                       // ops[0] is the constructor
    string s = "[null";
    for (size_t i = 1; i < ops.size(); i++) {
        s += ",";
        if (ops[i] == "push") { q.push(args[i]); s += "null"; }
        else if (ops[i] == "pop") s += to_string(q.pop());
        else if (ops[i] == "peek") s += to_string(q.peek());
        else s += q.empty() ? "true" : "false";
    }
    return s + "]";
}

int main() {
    vector<pair<vector<string>, vector<int>>> tests = {
        {{"MyQueue", "push", "push", "peek", "pop", "empty"}, {0, 1, 2, 0, 0, 0}},
        {{"MyQueue", "push", "push", "pop", "push", "pop", "pop", "empty"}, {0, 1, 2, 0, 3, 0, 0, 0}}};
    for (auto& [ops, args] : tests) {
        cout << "copy  : " << run<MyQueueCopy>(ops, args) << "\n";
        cout << "inOut : " << run<MyQueue>(ops, args) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - stack::pop() returns void: read top() first, then pop().
 * - template <class Q> lets one driver replay ops on any queue class.
 * - A private helper (pour) keeps pop and peek identical in their refill logic.
 */
