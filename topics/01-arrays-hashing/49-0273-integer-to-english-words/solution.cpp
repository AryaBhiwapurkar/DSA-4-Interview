/*
 * 0273. Integer to English Words  |  Hard  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/integer-to-english-words/
 *
 * Problem: Spell a non-negative int (<= 2^31 - 1) in English words.
 *
 * Examples:
 *   123         -> "One Hundred Twenty Three"
 *   12345       -> "Twelve Thousand Three Hundred Forty Five"
 *   1234567     -> "One Million Two Hundred Thirty Four Thousand Five Hundred Sixty Seven"
 *   0           -> "Zero"
 *   1000010     -> "One Million Ten"
 *   100         -> "One Hundred"
 *   2147483647  -> "Two Billion One Hundred Forty Seven Million Four Hundred Eighty Three Thousand Six Hundred Forty Seven"
 *
 * Approaches:
 *   1. Recursive by largest unit    O(log n) time, O(log n) stack
 *   2. Chunk by thousands  ⭐       O(log n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const vector<string> BELOW20 = {"",        "One",     "Two",       "Three",    "Four",     "Five",    "Six",
                                "Seven",   "Eight",   "Nine",      "Ten",      "Eleven",   "Twelve",  "Thirteen",
                                "Fourteen", "Fifteen", "Sixteen",  "Seventeen", "Eighteen", "Nineteen"};
const vector<string> TENS = {"", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};

string join(const vector<string>& w) {
    string s;
    for (auto& x : w)
        if (!x.empty()) s += (s.empty() ? "" : " ") + x;   // skip empty pieces: no double spaces
    return s;
}

// ---------- Approach 1: Recursive by Largest Unit ----------
string wordsRec(int n) {
    if (n < 20) return BELOW20[n];
    if (n < 100) return join({TENS[n / 10], wordsRec(n % 10)});
    if (n < 1000) return join({BELOW20[n / 100], "Hundred", wordsRec(n % 100)});
    for (auto [unit, name] : vector<pair<int, string>>{{1000000000, "Billion"}, {1000000, "Million"}, {1000, "Thousand"}})
        if (n >= unit) return join({wordsRec(n / unit), name, wordsRec(n % unit)});
    return "";
}

string numberToWordsRecursive(int num) {
    return num == 0 ? "Zero" : wordsRec(num);
}

// ---------- Approach 2: Chunk by Thousands ⭐ ----------
string below1000(int n) {                       // 0 -> "" (silent)
    return join({n >= 100 ? BELOW20[n / 100] : "", n >= 100 ? "Hundred" : "",
                 n % 100 < 20 ? BELOW20[n % 100] : TENS[n % 100 / 10], n % 100 < 20 ? "" : BELOW20[n % 10]});
}

string numberToWords(int num) {
    if (num == 0) return "Zero";
    const string SCALE[] = {"", "Thousand", "Million", "Billion"};
    vector<string> parts;                       // built from the lowest group up
    for (int g = 0; num > 0; g++, num /= 1000) {
        int chunk = num % 1000;
        if (chunk) parts.push_back(join({below1000(chunk), SCALE[g]}));   // zero group: no scale word
    }
    reverse(parts.begin(), parts.end());
    return join(parts);
}

// ---------- Driver ----------
int main() {
    vector<int> tests = {123, 12345, 1234567, 0, 1000010, 100, 2147483647};
    for (int n : tests) {
        cout << "recursive: \"" << numberToWordsRecursive(n) << "\"\n";
        cout << "chunks   : \"" << numberToWords(n) << "\"\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - join({a, b, c}) takes an initializer_list as a temporary vector<string>.
 * - for (auto [unit, name] : vector<pair<int,string>>{...}) loops over an inline table.
 * - (s.empty() ? "" : " ") + x: build the separator first so both sides are strings.
 */
