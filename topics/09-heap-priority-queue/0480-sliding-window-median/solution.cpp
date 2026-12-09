/*
 * 0480. Sliding Window Median  |  Hard  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/sliding-window-median/
 *
 * Problem: Median of every window of k consecutive elements (mean of the two
 *          middles for even k).
 *
 * Examples:
 *   [1,3,-1,-3,5,3,6,7], k=3          -> [1.00000,-1.00000,-1.00000,3.00000,5.00000,6.00000]
 *   [1,2,3,4,2,3,1,4,2], k=3          -> [2.00000,3.00000,3.00000,3.00000,2.00000,3.00000,2.00000]
 *   [2147483647,2147483647], k=2      -> [2147483647.00000]
 *   [1,4,2,3], k=4                    -> [2.50000]
 *   [1,1,1,1], k=2                    -> [1.00000,1.00000,1.00000]
 *   [5,2], k=1                        -> [5.00000,2.00000]
 *
 * Approaches:
 *   1. Sorted window, binary search insert/erase   O(n*k) time, O(k) space
 *   2. Two heaps + lazy deletion  ⭐               O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

double midOf(const vector<int>& w, int k) {    // w sorted, size k
    return k % 2 ? w[k / 2] : ((double)w[k / 2 - 1] + w[k / 2]) / 2;   // double: no overflow
}

// ---------- Approach 1: Sorted Window ----------
vector<double> medianSlidingWindowSorted(const vector<int>& nums, int k) {
    vector<int> w(nums.begin(), nums.begin() + k);
    sort(w.begin(), w.end());
    vector<double> res = {midOf(w, k)};
    for (size_t i = k; i < nums.size(); i++) {
        w.erase(lower_bound(w.begin(), w.end(), nums[i - k]));
        w.insert(upper_bound(w.begin(), w.end(), nums[i]), nums[i]);
        res.push_back(midOf(w, k));
    }
    return res;
}

// ---------- Approach 2: Two Heaps + Lazy Deletion ⭐ ----------
struct DualHeap {
    priority_queue<int> lo;                                   // smaller half (max-heap)
    priority_queue<int, vector<int>, greater<int>> hi;        // larger half (min-heap)
    unordered_map<int, int> delayed;                          // value -> pending deletions
    int k, loSize = 0, hiSize = 0;                            // VALID element counts
    explicit DualHeap(int k) : k(k) {}

    template <class H> void prune(H& h) {                     // pop delayed values off the top
        while (!h.empty()) {
            auto it = delayed.find(h.top());
            if (it == delayed.end() || it->second == 0) break;
            it->second--;
            h.pop();
        }
    }
    void balance() {                                          // keep loSize == hiSize or hiSize + 1
        if (loSize > hiSize + 1) {
            hi.push(lo.top()); lo.pop();
            loSize--; hiSize++;
            prune(lo);
        } else if (loSize < hiSize) {
            lo.push(hi.top()); hi.pop();
            hiSize--; loSize++;
            prune(hi);
        }
    }
    void insert(int x) {
        if (lo.empty() || x <= lo.top()) { lo.push(x); loSize++; }
        else { hi.push(x); hiSize++; }
        balance();
    }
    void erase(int x) {
        delayed[x]++;
        if (x <= lo.top()) {
            loSize--;
            if (x == lo.top()) prune(lo);
        } else {
            hiSize--;
            if (x == hi.top()) prune(hi);
        }
        balance();
    }
    double median() { return k % 2 ? lo.top() : ((double)lo.top() + hi.top()) / 2; }
};

vector<double> medianSlidingWindow(const vector<int>& nums, int k) {
    DualHeap dh(k);
    for (int i = 0; i < k; i++) dh.insert(nums[i]);
    vector<double> res = {dh.median()};
    for (size_t i = k; i < nums.size(); i++) {
        dh.insert(nums[i]);
        dh.erase(nums[i - k]);
        res.push_back(dh.median());
    }
    return res;
}

// ---------- Driver ----------
string str(const vector<double>& v) {
    ostringstream os;
    os << fixed << setprecision(5) << "[";
    for (size_t i = 0; i < v.size(); i++) os << (i ? "," : "") << v[i];
    os << "]";
    return os.str();
}

int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 3, -1, -3, 5, 3, 6, 7}, 3}, {{1, 2, 3, 4, 2, 3, 1, 4, 2}, 3},
                                            {{2147483647, 2147483647}, 2}, {{1, 4, 2, 3}, 4},
                                            {{1, 1, 1, 1}, 2}, {{5, 2}, 1}};
    for (auto& [nums, k] : tests) {
        cout << "sorted  : " << str(medianSlidingWindowSorted(nums, k)) << "\n";
        cout << "twoHeaps: " << str(medianSlidingWindow(nums, k)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - template <class H> void prune(H& h) works for both heap types.
 * - delayed.find() instead of delayed[x] avoids inserting zero entries while pruning.
 * - ((double)a + b) / 2 averages two ints without overflow or truncation.
 * - w.insert(upper_bound(...), x) keeps a vector sorted (O(k) shift).
 * - ostringstream << fixed << setprecision(5) formats doubles like LeetCode.
 */
