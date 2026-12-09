/*
 * 0622. Design Circular Queue  |  Medium  |  Design
 * Link: https://leetcode.com/problems/design-circular-queue/
 *
 * Problem: Bounded FIFO queue of capacity k that reuses freed slots:
 *          enQueue/deQueue (bool), Front/Rear (-1 if empty), isEmpty, isFull.
 *
 * Examples:
 *   k=3: enQueue 1,2,3,4, Rear, isFull, deQueue, enQueue 4, Rear
 *     -> [null,true,true,true,false,3,true,true,true,4]
 *   k=2: enQueue 1, enQueue 2, deQueue, enQueue 3, Front, Rear      (wrap-around)
 *     -> [null,true,true,true,true,2,3]
 *   k=1: deQueue, Front, Rear, isEmpty, enQueue 7, Rear              (empty queue)
 *     -> [null,false,-1,-1,true,true,7]
 *
 * Approaches:
 *   1. Linked list                    O(1) per op, O(k) space
 *   2. Array + head + count  ⭐       O(1) per op, O(k) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Linked List ----------
class MyCircularQueueList {
    struct Node {
        int val;
        Node* next = nullptr;
        Node(int v) : val(v) {}
    };
    Node *head = nullptr, *tail = nullptr;
    int size = 0, cap;
public:
    MyCircularQueueList(int k) : cap(k) {}
    ~MyCircularQueueList() { while (deQueue()) {} }
    bool enQueue(int v) {
        if (size == cap) return false;
        Node* n = new Node(v);
        if (tail) tail->next = n; else head = n;
        tail = n;
        size++;
        return true;
    }
    bool deQueue() {
        if (size == 0) return false;
        Node* old = head;
        head = head->next;
        if (!head) tail = nullptr;              // queue became empty
        delete old;
        size--;
        return true;
    }
    int Front() { return size ? head->val : -1; }
    int Rear() { return size ? tail->val : -1; }
    bool isEmpty() { return size == 0; }
    bool isFull() { return size == cap; }
};

// ---------- Approach 2: Array + head + count ⭐ ----------
class MyCircularQueue {
    vector<int> a;
    int head = 0, count = 0;                    // count resolves "empty vs full"
public:
    MyCircularQueue(int k) : a(k) {}
    bool enQueue(int v) {
        if (isFull()) return false;
        a[(head + count) % a.size()] = v;
        count++;
        return true;
    }
    bool deQueue() {
        if (isEmpty()) return false;
        head = (head + 1) % a.size();           // just move head; no need to clear the slot
        count--;
        return true;
    }
    int Front() { return isEmpty() ? -1 : a[head]; }
    int Rear() { return isEmpty() ? -1 : a[(head + count - 1) % a.size()]; }
    bool isEmpty() { return count == 0; }
    bool isFull() { return count == (int)a.size(); }
};

// ---------- Driver ----------
template <class Q>
void run(const string& label, const vector<string>& ops, const vector<vector<int>>& args) {
    Q q(args[0][0]);
    cout << label << ": [null";                 // ops[0] is the constructor
    for (size_t i = 1; i < ops.size(); i++) {
        cout << ",";
        const string& op = ops[i];
        if (op == "enQueue") cout << q.enQueue(args[i][0]);
        else if (op == "deQueue") cout << q.deQueue();
        else if (op == "Front") cout << q.Front();
        else if (op == "Rear") cout << q.Rear();
        else if (op == "isEmpty") cout << q.isEmpty();
        else cout << q.isFull();
    }
    cout << "]\n";
}

int main() {
    vector<pair<vector<string>, vector<vector<int>>>> tests = {
        {{"MyCircularQueue", "enQueue", "enQueue", "enQueue", "enQueue", "Rear", "isFull", "deQueue", "enQueue", "Rear"},
         {{3}, {1}, {2}, {3}, {4}, {}, {}, {}, {4}, {}}},
        {{"MyCircularQueue", "enQueue", "enQueue", "deQueue", "enQueue", "Front", "Rear"},
         {{2}, {1}, {2}, {}, {3}, {}, {}}},
        {{"MyCircularQueue", "deQueue", "Front", "Rear", "isEmpty", "enQueue", "Rear"},
         {{1}, {}, {}, {}, {}, {7}, {}}},
    };
    cout << boolalpha;
    for (auto& [ops, args] : tests) {
        run<MyCircularQueueList>("list ", ops, args);
        run<MyCircularQueue>("array", ops, args);
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Constructor initialiser list: MyCircularQueue(int k) : a(k) {} sizes the vector once.
 * - (head + count) % a.size() wraps the index; avoid (i - 1) % k, which can go negative.
 * - Node *head = nullptr, *tail = nullptr; needs * on each name.
 * - A destructor that pops everything frees the list nodes.
 */
