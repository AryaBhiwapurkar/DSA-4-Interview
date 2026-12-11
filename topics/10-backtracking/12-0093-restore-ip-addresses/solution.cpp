/*
 * 0093. Restore IP Addresses  |  Medium  |  Backtracking
 * Link: https://leetcode.com/problems/restore-ip-addresses/
 *
 * Problem: All valid IPv4 addresses formed by inserting 3 dots into a digit string.
 *
 * Examples:
 *   "25525511135"   -> [255.255.11.135,255.255.111.35]
 *   "0000"          -> [0.0.0.0]
 *   "101023"        -> [1.0.10.23,1.0.102.3,10.1.0.23,10.10.2.3,101.0.2.3]
 *   "1111"          -> [1.1.1.1]
 *   "010010"        -> [0.10.0.10,0.100.1.0]
 *   "123"           -> []
 *
 * Approaches:
 *   1. Three nested loops over cut lengths   O(27 n) time, O(1) extra
 *   2. Backtracking  ⭐                      O(81 n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

bool validSeg(const string& s, int start, int len) {
    if (len < 1 || len > 3 || start + len > (int)s.size()) return false;
    if (len > 1 && s[start] == '0') return false;          // leading zero
    return stoi(s.substr(start, len)) <= 255;              // safe: at most 3 digits
}

// ---------- Approach 1: Three Nested Loops Over Cut Lengths ----------
vector<string> restoreIpAddressesLoops(const string& s) {
    vector<string> res;
    int n = s.size();
    for (int a = 1; a <= 3; a++)
        for (int b = 1; b <= 3; b++)
            for (int c = 1; c <= 3; c++) {
                int d = n - a - b - c;         // the 4th segment is the rest
                if (validSeg(s, 0, a) && validSeg(s, a, b) && validSeg(s, a + b, c) && validSeg(s, a + b + c, d))
                    res.push_back(s.substr(0, a) + "." + s.substr(a, b) + "." + s.substr(a + b, c) + "." +
                                  s.substr(a + b + c));
            }
    return res;
}

// ---------- Approach 2: Backtracking ⭐ ----------
void bt(const string& s, int start, vector<string>& parts, vector<string>& res) {
    int left = 4 - parts.size(), rest = s.size() - start;
    if (rest < left || rest > 3 * left) return;            // can't fit the remaining parts
    if (left == 0) {
        res.push_back(parts[0] + "." + parts[1] + "." + parts[2] + "." + parts[3]);
        return;
    }
    for (int len = 1; len <= 3; len++) {
        if (!validSeg(s, start, len)) continue;
        parts.push_back(s.substr(start, len));
        bt(s, start + len, parts, res);
        parts.pop_back();
    }
}

vector<string> restoreIpAddresses(const string& s) {
    vector<string> parts, res;
    bt(s, 0, parts, res);
    return res;
}

// ---------- Driver ----------
string str(const vector<string>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + v[i];
    return s + "]";
}

int main() {
    for (string s : {"25525511135", "0000", "101023", "1111", "010010", "123"}) {
        cout << "loops: " << str(restoreIpAddressesLoops(s)) << "\n";
        cout << "bt   : " << str(restoreIpAddresses(s)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - s.substr(pos, len) copies a piece; s.substr(pos) takes the rest.
 * - stoi(...) only after limiting to 3 digits, so it never overflows.
 * - The prune (rest < left || rest > 3 * left) also handles the "4 parts, string used up" check.
 */
