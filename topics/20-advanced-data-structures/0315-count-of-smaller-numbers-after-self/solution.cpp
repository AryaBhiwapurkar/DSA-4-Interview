/*
 * 0315. Count of Smaller Numbers After Self  |  Hard  |  Advanced Data Structures
 * Link: https://leetcode.com/problems/count-of-smaller-numbers-after-self/
 *
 * Problem: For each element, count elements to its right that are strictly smaller.
 *
 * Examples:
 *   [5,2,6,1]      -> [2,1,1,0]
 *   [-1]           -> [0]
 *   [-1,-1]        -> [0,0]
 *   [3,2,2,6,1]    -> [3,1,1,1,0]
 *
 * Approaches:
 *   1. Brute force                   O(n^2) time, O(1) space
 *   2. Fenwick tree over ranks  ⭐   O(n log n) time, O(n) space   <- go-to
 *   3. Merge sort with indices       O(n log n) time, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Brute Force ----------
vector<int> countSmallerBrute(const vector<int>& nums) {
    int n = nums.size();
    vector<int> res(n, 0);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (nums[j] < nums[i]) res[i]++;
    return res;
}

// ---------- Approach 2: Fenwick Tree over Ranks ⭐ ----------
vector<int> countSmaller(const vector<int>& nums) {
    vector<int> vals(nums);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int k = vals.size(), n = nums.size();
    vector<int> t(k + 1, 0), res(n);
    for (int i = n - 1; i >= 0; i--) {         // right to left: the tree holds "after self"
        int r = lower_bound(vals.begin(), vals.end(), nums[i]) - vals.begin() + 1;   // rank 1..k
        int s = 0;
        for (int j = r - 1; j > 0; j -= j & -j) s += t[j];   // ranks strictly below
        res[i] = s;
        for (int j = r; j <= k; j += j & -j) t[j]++;
    }
    return res;
}

// ---------- Approach 3: Merge Sort with Indices ----------
void mergeSort(vector<int>& idx, int lo, int hi, const vector<int>& a, vector<int>& res) {   // [lo, hi)
    if (hi - lo <= 1) return;
    int mid = (lo + hi) / 2;
    mergeSort(idx, lo, mid, a, res);
    mergeSort(idx, mid, hi, a, res);
    vector<int> tmp;
    int i = lo, j = mid;
    while (i < mid || j < hi) {
        if (j == hi || (i < mid && a[idx[i]] <= a[idx[j]])) {   // <= keeps equal values uncounted
            res[idx[i]] += j - mid;            // right elements already placed are smaller
            tmp.push_back(idx[i++]);
        } else {
            tmp.push_back(idx[j++]);
        }
    }
    copy(tmp.begin(), tmp.end(), idx.begin() + lo);
}

vector<int> countSmallerMergeSort(const vector<int>& nums) {
    int n = nums.size();
    vector<int> idx(n), res(n, 0);
    iota(idx.begin(), idx.end(), 0);
    mergeSort(idx, 0, n, nums, res);
    return res;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{5, 2, 6, 1}, {-1}, {-1, -1}, {3, 2, 2, 6, 1}};
    for (auto& t : tests) {
        cout << "brute    : " << str(countSmallerBrute(t)) << "\n";
        cout << "fenwick  : " << str(countSmaller(t)) << "\n";
        cout << "mergesort: " << str(countSmallerMergeSort(t)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - sort + unique + erase deduplicates; lower_bound(...) - begin() + 1 gives a 1-based rank.
 * - iota(idx.begin(), idx.end(), 0) fills 0, 1, 2, ... for index sorting.
 * - copy(tmp.begin(), tmp.end(), idx.begin() + lo) writes the merged run back in place.
 */
