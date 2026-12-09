/*
 * 0168. Excel Sheet Column Title  |  Easy  |  Math & Geometry
 * Link: https://leetcode.com/problems/excel-sheet-column-title/
 *
 * Problem: Column number -> spreadsheet column letters (1 = A, 26 = Z, 27 = AA).
 *
 * Examples:
 *   1            -> "A"
 *   28           -> "AB"
 *   701          -> "ZY"
 *   26           -> "Z"
 *   52           -> "AZ"
 *   2147483647   -> "FXSHRXW"
 *
 * Approaches:
 *   1. Mod 26 with a Z fix-up             O(log n) time, O(1) extra
 *   2. Decrement before each digit  ⭐    O(log n) time, O(1) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Mod 26 with a Z Fix-up ----------
string convertToTitleFixup(int n) {
    string s;
    while (n > 0) {
        int r = n % 26;
        if (r == 0) { s += 'Z'; n = n / 26 - 1; }   // Z = 26: borrow one from the next place
        else { s += char('A' + r - 1); n /= 26; }
    }
    reverse(s.begin(), s.end());
    return s;
}

// ---------- Approach 2: Decrement Before Each Digit ⭐ ----------
string convertToTitle(int columnNumber) {
    string s;
    while (columnNumber > 0) {
        columnNumber--;                         // digits 1..26 -> 0..25
        s += char('A' + columnNumber % 26);
        columnNumber /= 26;
    }
    reverse(s.begin(), s.end());                // built least significant first
    return s;
}

// ---------- Driver ----------
int main() {
    for (int n : {1, 28, 701, 26, 52, INT_MAX}) {
        cout << "fixup    : " << convertToTitleFixup(n) << "\n";
        cout << "decrement: " << convertToTitle(n) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - char('A' + k) converts the int result back to a letter before appending.
 * - reverse(s.begin(), s.end()) flips the right-to-left digits.
 * - Decrementing the parameter is fine: it's a copy (passed by value).
 */
