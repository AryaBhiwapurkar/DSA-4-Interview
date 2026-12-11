/*
 * 0912. Sort an Array  |  Medium  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/sort-an-array/
 *
 * Problem: Sort ascending without library sort, O(n log n), minimal extra space.
 *
 * Examples:
 *   [5,2,3,1]         -> [1,2,3,5]
 *   [5,1,1,2,0,0]     -> [0,0,1,1,2,5]
 *   [1]               -> [1]
 *   [-3,10,-3,0]      -> [-3,-3,0,10]
 *   [9,8,7,6,5,4]     -> [4,5,6,7,8,9]
 *
 * Approaches:
 *   1. Built-in sort (baseline only)   O(n log n) time
 *   2. Merge sort  ⭐                  O(n log n) time, O(n) space   <- go-to
 *   3. Heap sort                       O(n log n) time, O(1) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Built-in Sort (baseline) ----------
vector<int> sortArrayBuiltin(vector<int> nums) {
    sort(nums.begin(), nums.end());
    return nums;
}

// ---------- Approach 2: Merge Sort ⭐ ----------
void mergeSort(vector<int>& a, vector<int>& buf, int lo, int hi) {   // sorts a[lo, hi)
    if (hi - lo <= 1) return;
    int mid = lo + (hi - lo) / 2;
    mergeSort(a, buf, lo, mid);
    mergeSort(a, buf, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) buf[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];   // <= keeps it stable
    while (i < mid) buf[k++] = a[i++];
    while (j < hi) buf[k++] = a[j++];
    copy(buf.begin() + lo, buf.begin() + hi, a.begin() + lo);
}

vector<int> sortArray(vector<int> nums) {
    vector<int> buf(nums.size());
    mergeSort(nums, buf, 0, nums.size());
    return nums;
}

// ---------- Approach 3: Heap Sort ----------
void siftDown(vector<int>& a, int i, int end) {   // max-heap within a[0, end)
    while (2 * i + 1 < end) {
        int c = 2 * i + 1;
        if (c + 1 < end && a[c + 1] > a[c]) c++;   // larger child
        if (a[i] >= a[c]) return;
        swap(a[i], a[c]);
        i = c;
    }
}

vector<int> sortArrayHeap(vector<int> a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) siftDown(a, i, n);   // heapify bottom-up: O(n)
    for (int end = n - 1; end > 0; end--) {
        swap(a[0], a[end]);                                    // max goes to its final slot
        siftDown(a, 0, end);
    }
    return a;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ", " : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{5, 2, 3, 1}, {5, 1, 1, 2, 0, 0}, {1}, {-3, 10, -3, 0}, {9, 8, 7, 6, 5, 4}};
    for (auto& nums : tests) {
        cout << "builtin: " << str(sortArrayBuiltin(nums)) << "\n";
        cout << "merge  : " << str(sortArray(nums)) << "\n";
        cout << "heap   : " << str(sortArrayHeap(nums)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - copy(src_first, src_last, dst_first) moves a merged run from the buffer back into place.
 * - buf[k++] = cond ? a[i++] : a[j++]; takes the smaller head and advances that pointer.
 * - std::make_heap / std::sort_heap implement approach 3 in two calls.
 */
