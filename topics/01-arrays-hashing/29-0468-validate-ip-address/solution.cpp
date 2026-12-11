/*
 * 0468. Validate IP Address  |  Medium  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/validate-ip-address/
 *
 * Problem: Return "IPv4", "IPv6" or "Neither" for the given string.
 *
 * Examples:
 *   "172.16.254.1"                                -> IPv4
 *   "2001:0db8:85a3:0:0:8A2E:0370:7334"           -> IPv6
 *   "256.256.256.256"                             -> Neither
 *   "1.0.1."                                      -> Neither
 *   "01.01.01.01"                                 -> Neither
 *   "2001:0db8:85a3::8A2E:037j:7334"              -> Neither
 *   "1e1.4.5.6"                                   -> Neither
 *   "02001:0db8:85a3:0000:0000:8a2e:0370:7334"    -> Neither
 *   "0.0.0.0"                                     -> IPv4
 *
 * Approaches:
 *   1. Regular expressions          O(n) time, O(1) space
 *   2. Split and validate  ⭐       O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Regular Expressions ----------
string validIPAddressRegex(const string& ip) {
    static const string part = "(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9][0-9]|[0-9])";
    static const regex v4(part + "(\\." + part + "){3}");
    static const regex v6("[0-9a-fA-F]{1,4}(:[0-9a-fA-F]{1,4}){7}");
    if (regex_match(ip, v4)) return "IPv4";   // regex_match must match the whole string
    if (regex_match(ip, v6)) return "IPv6";
    return "Neither";
}

// ---------- Approach 2: Split and Validate ⭐ ----------
vector<string> splitKeepEmpty(const string& s, char sep) {   // getline would drop a trailing empty part
    vector<string> parts(1);
    for (char c : s) {
        if (c == sep) parts.emplace_back();
        else parts.back() += c;
    }
    return parts;
}

bool isV4Part(const string& p) {
    if (p.empty() || p.size() > 3) return false;
    for (char c : p)
        if (!isdigit((unsigned char)c)) return false;   // check chars before stoi
    if (p.size() > 1 && p[0] == '0') return false;      // leading zero
    return stoi(p) <= 255;
}

bool isV6Part(const string& p) {
    if (p.empty() || p.size() > 4) return false;
    for (char c : p)
        if (!isxdigit((unsigned char)c)) return false;
    return true;
}

string validIPAddress(const string& queryIP) {
    if (count(queryIP.begin(), queryIP.end(), '.') == 3) {
        auto parts = splitKeepEmpty(queryIP, '.');
        if (all_of(parts.begin(), parts.end(), isV4Part)) return "IPv4";
    } else if (count(queryIP.begin(), queryIP.end(), ':') == 7) {
        auto parts = splitKeepEmpty(queryIP, ':');
        if (all_of(parts.begin(), parts.end(), isV6Part)) return "IPv6";
    }
    return "Neither";
}

// ---------- Driver ----------
int main() {
    vector<string> tests = {"172.16.254.1", "2001:0db8:85a3:0:0:8A2E:0370:7334", "256.256.256.256", "1.0.1.",
                            "01.01.01.01", "2001:0db8:85a3::8A2E:037j:7334", "1e1.4.5.6",
                            "02001:0db8:85a3:0000:0000:8a2e:0370:7334", "0.0.0.0"};
    for (auto& ip : tests) {
        cout << "regex: " << validIPAddressRegex(ip) << "\n";
        cout << "split: " << validIPAddress(ip) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - std::regex_match requires the whole string to match; regex_search finds a substring.
 * - isdigit / isxdigit take an unsigned char cast to avoid UB on negative chars.
 * - all_of(begin, end, pred) checks every element; a plain function name works as the predicate.
 */
