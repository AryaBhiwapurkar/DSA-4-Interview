/*
 * 0341. Flatten Nested List Iterator  |  Medium  |  Stack
 * Link: https://leetcode.com/problems/flatten-nested-list-iterator/
 *
 * Problem: Iterator (next, hasNext) over the integers of a nested list, in
 *          flattened left-to-right order.
 *
 * Examples:
 *   [[1,1],2,[1,1]]     -> [1,1,2,1,1]
 *   [1,[4,[6]]]         -> [1,4,6]
 *   [[],[[]],3]         -> [3]
 *   []                  -> []
 *
 * Approaches:
 *   1. Flatten up front                 O(N) init, O(1) per call, O(N) space
 *   2. Lazy stack of (list, index)  ⭐  O(1) amortized per call, O(depth) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// Minimal stand-in for LeetCode's NestedInteger interface.
class NestedInteger {
    bool isInt = false;
    int val = 0;
    vector<NestedInteger> lst;
public:
    static NestedInteger ofInt(int v) { NestedInteger n; n.isInt = true; n.val = v; return n; }
    static NestedInteger ofList(vector<NestedInteger> l) { NestedInteger n; n.lst = move(l); return n; }
    bool isInteger() const { return isInt; }
    int getInteger() const { return val; }
    const vector<NestedInteger>& getList() const { return lst; }
};

// ---------- Approach 1: Flatten Up Front ----------
class NestedIteratorFlat {
    vector<int> vals;
    size_t pos = 0;
    void collect(const vector<NestedInteger>& l) {
        for (auto& x : l)
            if (x.isInteger()) vals.push_back(x.getInteger());
            else collect(x.getList());
    }
public:
    NestedIteratorFlat(const vector<NestedInteger>& nestedList) { collect(nestedList); }
    int next() { return vals[pos++]; }
    bool hasNext() { return pos < vals.size(); }
};

// ---------- Approach 2: Lazy Stack of (List, Index) ⭐ ----------
class NestedIterator {
    using It = vector<NestedInteger>::const_iterator;
    vector<pair<It, It>> st;                       // (current position, end) per open list
public:
    NestedIterator(const vector<NestedInteger>& nestedList) { st.push_back({nestedList.begin(), nestedList.end()}); }
    bool hasNext() {
        while (!st.empty()) {
            auto& [cur, end] = st.back();
            if (cur == end) { st.pop_back(); continue; }   // finished this list
            if (cur->isInteger()) return true;
            const auto& inner = cur->getList();            // reference: iterators must outlive this call
            ++cur;
            st.push_back({inner.begin(), inner.end()});    // descend into the sub-list
        }
        return false;
    }
    int next() {
        hasNext();                                         // don't rely on the caller
        return (st.back().first++)->getInteger();
    }
};

// ---------- Driver ----------
NestedInteger parse(const string& s, size_t& i) {          // "[1,[2]]" -> NestedInteger
    if (s[i] == '[') {
        vector<NestedInteger> l;
        i++;
        while (s[i] != ']') {
            l.push_back(parse(s, i));
            if (s[i] == ',') i++;
        }
        i++;
        return NestedInteger::ofList(move(l));
    }
    size_t j = i;
    while (j < s.size() && (isdigit(s[j]) || s[j] == '-')) j++;
    int v = stoi(s.substr(i, j - i));
    i = j;
    return NestedInteger::ofInt(v);
}

template <class It> string run(const vector<NestedInteger>& l) {
    It it(l);
    string s = "[";
    bool first = true;
    while (it.hasNext()) { s += (first ? "" : ",") + to_string(it.next()); first = false; }
    return s + "]";
}

int main() {
    vector<string> tests = {"[[1,1],2,[1,1]]", "[1,[4,[6]]]", "[[],[[]],3]", "[]"};
    for (auto& t : tests) {
        size_t i = 0;
        NestedInteger root = parse(t, i);
        cout << "flat : " << run<NestedIteratorFlat>(root.getList()) << "\n";
        cout << "stack: " << run<NestedIterator>(root.getList()) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<T>::const_iterator pairs (cur, end) act as one stack frame per open list.
 * - auto& [cur, end] = st.back(); binds references, so ++cur updates the frame in place.
 * - (st.back().first++)->getInteger() reads the element, then advances the iterator.
 * - Static factory functions (ofInt / ofList) build the test structure.
 */
