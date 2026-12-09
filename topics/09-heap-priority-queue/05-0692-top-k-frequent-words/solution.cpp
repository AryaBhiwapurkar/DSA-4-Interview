/*
 * 0692. Top K Frequent Words  |  Medium  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/top-k-frequent-words/
 *
 * Problem: k most frequent words, by frequency desc, ties alphabetical.
 *
 * Examples:
 *   ["i","love","leetcode","i","love","coding"], k=2                      -> [i,love]
 *   ["the","day","is","sunny","the","the","the","sunny","is","is"], k=4   -> [the,is,sunny,day]
 *   ["c","b","a"], k=2                                                    -> [a,b]
 *   ["b","a","b","a","c"], k=3                                            -> [a,b,c]
 *
 * Approaches:
 *   1. Count + sort              O(n log n) time, O(n) space
 *   2. Count + size-k heap  ⭐   O(n log k) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Count + Sort ----------
vector<string> topKFrequentSort(const vector<string>& words, int k) {
    unordered_map<string, int> cnt;
    for (auto& w : words) cnt[w]++;
    vector<pair<int, string>> v;
    for (auto& [w, c] : cnt) v.push_back({-c, w});   // (-count, word): ascending = desired order
    sort(v.begin(), v.end());
    vector<string> res;
    for (int i = 0; i < k; i++) res.push_back(v[i].second);
    return res;
}

// ---------- Approach 2: Count + Size-k Heap ⭐ ----------
vector<string> topKFrequent(const vector<string>& words, int k) {
    unordered_map<string, int> cnt;
    for (auto& w : words) cnt[w]++;
    // cmp(a, b) = "a is better than b": then the top of the heap is the WORST candidate
    auto cmp = [](const pair<int, string>& a, const pair<int, string>& b) {
        return a.first != b.first ? a.first > b.first : a.second < b.second;
    };
    priority_queue<pair<int, string>, vector<pair<int, string>>, decltype(cmp)> pq(cmp);
    for (auto& [w, c] : cnt) {
        pq.push({c, w});
        if ((int)pq.size() > k) pq.pop();     // evict the worst
    }
    vector<string> res;
    while (!pq.empty()) { res.push_back(pq.top().second); pq.pop(); }
    reverse(res.begin(), res.end());           // popped worst-first
    return res;
}

// ---------- Driver ----------
string str(const vector<string>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + v[i];
    return s + "]";
}

int main() {
    vector<pair<vector<string>, int>> tests = {
        {{"i", "love", "leetcode", "i", "love", "coding"}, 2},
        {{"the", "day", "is", "sunny", "the", "the", "the", "sunny", "is", "is"}, 4},
        {{"c", "b", "a"}, 2},
        {{"b", "a", "b", "a", "c"}, 3}};
    for (auto& [w, k] : tests) {
        cout << "sort: " << str(topKFrequentSort(w, k)) << "\n";
        cout << "heap: " << str(topKFrequent(w, k)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<T, vector<T>, decltype(cmp)> pq(cmp); takes a lambda comparator.
 * - The comparator is "less than": the element that is "largest" under it sits on top.
 * - Sorting (-count, word) pairs ascending gives count desc, word asc in one go.
 */
