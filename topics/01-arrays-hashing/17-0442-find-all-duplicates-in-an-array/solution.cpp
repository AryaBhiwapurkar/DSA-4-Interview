/*
 * 0442. Find All Duplicates in an Array  |  Medium  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/find-all-duplicates-in-an-array/
 *
 * Problem: Values are in 1..n, each appears once or twice. Return the values
 *          that appear twice (O(n) time, O(1) extra space). Printed sorted.
 *
 * Examples:
 *   [4,3,2,7,8,2,3,1]  -> [2,3]
 *   [1,1,2]            -> [1]
 *   [1]                -> []
 *   [1,1,2,2]          -> [1,2]
 *   [3,1,2]            -> []
 *
 * Approaches:
 *   1. Hash set             O(n) time, O(n) space
 *   2. Sign marking  ⭐     O(n) time, O(1) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Hash Set ----------
vector<int> findDuplicatesSet(const vector<int>& nums) {
    unordered_set<int> seen;
    vector<int> res;
    for (int v : nums)
        if (!seen.insert(v).second) res.push_back(v);   // insert fails -> seen before
    return res;
}

// ---------- Approach 2: Sign Marking ⭐ ----------
vector<int> findDuplicates(vector<int> nums) {   // by value: marking stays local
    vector<int> res;
    for (int x : nums) {
        int v = abs(x);                  // an earlier step may have negated it
        if (nums[v - 1] < 0) res.push_back(v);
        else nums[v - 1] = -nums[v - 1];
    }
    return res;
}

// ---------- Driver ----------
string str(vector<int> v) {
    sort(v.begin(), v.end());
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{4, 3, 2, 7, 8, 2, 3, 1}, {1, 1, 2}, {1}, {1, 1, 2, 2}, {3, 1, 2}};
    for (auto& nums : tests) {
        cout << "set : " << str(findDuplicatesSet(nums)) << "\n";
        cout << "sign: " << str(findDuplicates(nums)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - unordered_set::insert returns {iterator, bool}; .second is false if the value was already present.
 * - Taking vector<int> by value gives a private copy to mark in place.
 * - abs(int) from <cstdlib> strips the sign mark.
 */
