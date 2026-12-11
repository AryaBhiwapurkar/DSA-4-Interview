/*
 * 0321. Create Maximum Number  |  Hard  |  Stack
 * Link: https://leetcode.com/problems/create-maximum-number/
 *
 * Problem: Largest k-digit number taking digits from two arrays, keeping each
 *          array's relative order.
 *
 * Examples:
 *   [3,4,6,5], [9,1,2,5,8,3], k=5                    -> [9,8,6,5,3]
 *   [6,7], [6,0,4], k=5                              -> [6,7,6,0,4]
 *   [3,9], [8,9], k=3                                -> [9,8,9]
 *   [2,5,6,4,4,0], [7,3,8,0,6,5,7,6,2], k=15         -> [7,3,8,2,5,6,4,4,0,6,5,7,6,2,0]
 *
 * Approaches:
 *   1. Split + window-max picking                 O(k*(m+n)*k + k^3) time, O(k) space
 *   2. Split + monotonic stack + suffix merge  ⭐ O(k*(m+n+k^2)) time, O(m+n+k) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// Largest sequence formed by merging a and b, preserving each one's order.
vector<int> mergeMax(const vector<int>& a, const vector<int>& b) {
    vector<int> res;
    size_t i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        // take from the side whose remaining suffix is larger: ties are decided later
        if (lexicographical_compare(a.begin() + i, a.end(), b.begin() + j, b.end())) res.push_back(b[j++]);
        else res.push_back(a[i++]);
    }
    return res;
}

// ---------- Approach 1: Split + Window-Max Picking ----------
vector<int> maxSubScan(const vector<int>& a, int t) {
    vector<int> res;
    int n = a.size(), from = 0;
    for (int j = 0; j < t; j++) {
        int best = from;
        for (int i = from; i <= n - (t - j); i++)
            if (a[i] > a[best]) best = i;            // first maximum leaves the most room
        res.push_back(a[best]);
        from = best + 1;
    }
    return res;
}

vector<int> maxNumberScan(const vector<int>& n1, const vector<int>& n2, int k) {
    vector<int> best;
    for (int i = max(0, k - (int)n2.size()); i <= min(k, (int)n1.size()); i++)
        best = max(best, mergeMax(maxSubScan(n1, i), maxSubScan(n2, k - i)));
    return best;
}

// ---------- Approach 2: Split + Monotonic Stack + Suffix Merge ⭐ ----------
vector<int> maxSub(const vector<int>& a, int t) {
    vector<int> st;
    int drop = a.size() - t;                         // how many digits we may skip
    for (int x : a) {
        while (!st.empty() && drop > 0 && st.back() < x) { st.pop_back(); drop--; }
        st.push_back(x);
    }
    st.resize(t);                                    // leftover budget: cut from the end
    return st;
}

vector<int> maxNumber(const vector<int>& nums1, const vector<int>& nums2, int k) {
    vector<int> best;
    for (int i = max(0, k - (int)nums2.size()); i <= min(k, (int)nums1.size()); i++)
        best = max(best, mergeMax(maxSub(nums1, i), maxSub(nums2, k - i)));   // vectors compare lexicographically
    return best;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<tuple<vector<int>, vector<int>, int>> tests = {
        {{3, 4, 6, 5}, {9, 1, 2, 5, 8, 3}, 5},
        {{6, 7}, {6, 0, 4}, 5},
        {{3, 9}, {8, 9}, 3},
        {{2, 5, 6, 4, 4, 0}, {7, 3, 8, 0, 6, 5, 7, 6, 2}, 15}};
    for (auto& [a, b, k] : tests) {
        cout << "scan : " << str(maxNumberScan(a, b, k)) << "\n";
        cout << "stack: " << str(maxNumber(a, b, k)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - lexicographical_compare(a1, a2, b1, b2) compares two iterator ranges without copying.
 * - std::max on two vectors uses their lexicographic operator<.
 * - st.resize(t) drops trailing elements when the drop budget wasn't used up.
 */
