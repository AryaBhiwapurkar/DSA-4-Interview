/*
 * 0047. Permutations II  |  Medium  |  Backtracking
 * Link: https://leetcode.com/problems/permutations-ii/
 *
 * Problem: All distinct permutations of numbers that may contain duplicates.
 *          (Printed in lexicographic order.)
 *
 * Examples:
 *   [1,1,2]   -> [[1,1,2],[1,2,1],[2,1,1]]
 *   [1,2,3]   -> [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
 *   [2,2,2]   -> [[2,2,2]]
 *   [1]       -> [[1]]
 *
 * Approaches:
 *   1. All permutations + set          O(n * n!) time, O(n * n!) space
 *   2. Sort + used[] + skip rule  ⭐   O(n * n!) time, O(n) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: All Permutations + Set ----------
void allPerms(vector<int>& nums, int i, set<vector<int>>& out) {
    if (i == (int)nums.size()) { out.insert(nums); return; }
    for (int j = i; j < (int)nums.size(); j++) {
        swap(nums[i], nums[j]);                // fix nums[j] at position i
        allPerms(nums, i + 1, out);
        swap(nums[i], nums[j]);
    }
}

vector<vector<int>> permuteUniqueSet(vector<int> nums) {
    set<vector<int>> out;                      // dedupes and sorts
    allPerms(nums, 0, out);
    return vector<vector<int>>(out.begin(), out.end());
}

// ---------- Approach 2: Sort + used[] + Skip Rule ⭐ ----------
void bt(const vector<int>& nums, vector<bool>& used, vector<int>& path, vector<vector<int>>& res) {
    if (path.size() == nums.size()) { res.push_back(path); return; }
    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;
        if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;   // equal values in order only
        used[i] = true;
        path.push_back(nums[i]);
        bt(nums, used, path, res);
        path.pop_back();
        used[i] = false;
    }
}

vector<vector<int>> permuteUnique(vector<int> nums) {
    sort(nums.begin(), nums.end());            // equal values must be adjacent
    vector<bool> used(nums.size(), false);
    vector<int> path;
    vector<vector<int>> res;
    bt(nums, used, path, res);
    return res;
}

// ---------- Driver ----------
string str(const vector<vector<int>>& r) {
    string s = "[";
    for (size_t i = 0; i < r.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < r[i].size(); j++) s += (j ? "," : "") + to_string(r[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{1, 1, 2}, {1, 2, 3}, {2, 2, 2}, {1}};
    for (auto& v : tests) {
        cout << "set : " << str(permuteUniqueSet(v)) << "\n";
        cout << "skip: " << str(permuteUnique(v)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - set<vector<int>> dedupes whole vectors and keeps them in lexicographic order.
 * - vector<vector<int>>(s.begin(), s.end()) converts a set to a vector.
 * - res.push_back(path) copies path, so later pop_back() calls don't affect it.
 * - Swap-based permutation: swap, recurse on i + 1, swap back.
 */
