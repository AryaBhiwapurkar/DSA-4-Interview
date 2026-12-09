/*
 * 0415. Add Strings  |  Easy  |  Math & Geometry
 * Link: https://leetcode.com/problems/add-strings/
 *
 * Problem: Sum two non-negative decimal strings without big-int conversion.
 *
 * Examples:
 *   "11"  + "123"   -> "134"
 *   "456" + "77"    -> "533"
 *   "0"   + "0"     -> "0"
 *   "999" + "1"     -> "1000"
 *   "5"   + "5"     -> "10"
 *
 * Approaches:
 *   1. Reverse, add by index, reverse back   O(max(m,n)) time, O(max(m,n)) space
 *   2. Two pointers from the right  ⭐       O(max(m,n)) time, O(max(m,n)) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Reverse, Add Index by Index, Reverse Back ----------
string addStringsReverse(string a, string b) {
    reverse(a.begin(), a.end());                // index k = 10^k digit
    reverse(b.begin(), b.end());
    string res;
    int carry = 0;
    for (size_t k = 0; k < max(a.size(), b.size()); k++) {
        int s = carry + (k < a.size() ? a[k] - '0' : 0) + (k < b.size() ? b[k] - '0' : 0);
        res += char('0' + s % 10);
        carry = s / 10;
    }
    if (carry) res += '1';
    reverse(res.begin(), res.end());
    return res;
}

// ---------- Approach 2: Two Pointers from the Right ⭐ ----------
string addStrings(const string& num1, const string& num2) {
    int i = num1.size() - 1, j = num2.size() - 1, carry = 0;
    string res;
    while (i >= 0 || j >= 0 || carry) {         // carry keeps the loop alive for "999"+"1"
        int s = carry;
        if (i >= 0) s += num1[i--] - '0';
        if (j >= 0) s += num2[j--] - '0';
        res += char('0' + s % 10);
        carry = s / 10;
    }
    reverse(res.begin(), res.end());            // appended least significant first
    return res;
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"11", "123"}, {"456", "77"}, {"0", "0"}, {"999", "1"}, {"5", "5"}};
    for (auto& [a, b] : tests) {
        cout << "reverse : " << addStringsReverse(a, b) << "\n";
        cout << "pointers: " << addStrings(a, b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - ch - '0' turns a digit char into its value; char('0' + d) goes back.
 * - Append + reverse once is O(n); res.insert(0, ...) per digit is O(n^2).
 * - Taking string by value (string a) gives a local copy you may reverse.
 */
