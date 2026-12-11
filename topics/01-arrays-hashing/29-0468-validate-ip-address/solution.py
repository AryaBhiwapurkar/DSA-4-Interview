"""
0468. Validate IP Address  |  Medium  |  Arrays & Hashing
Link: https://leetcode.com/problems/validate-ip-address/

Problem: Return "IPv4", "IPv6" or "Neither" for the given string.

Examples:
  "172.16.254.1"                                -> IPv4
  "2001:0db8:85a3:0:0:8A2E:0370:7334"           -> IPv6
  "256.256.256.256"                             -> Neither
  "1.0.1."                                      -> Neither
  "01.01.01.01"                                 -> Neither
  "2001:0db8:85a3::8A2E:037j:7334"              -> Neither
  "1e1.4.5.6"                                   -> Neither
  "02001:0db8:85a3:0000:0000:8a2e:0370:7334"    -> Neither
  "0.0.0.0"                                     -> IPv4

Approaches:
  1. Regular expressions          O(n) time, O(1) space
  2. Split and validate  ⭐       O(n) time, O(n) space   <- go-to
"""

import re

V4_PART = r"(25[0-5]|2[0-4]\d|1\d\d|[1-9]\d|\d)"
V4 = re.compile(rf"{V4_PART}(\.{V4_PART}){{3}}")
V6 = re.compile(r"[0-9a-fA-F]{1,4}(:[0-9a-fA-F]{1,4}){7}")


# ---------- Approach 1: Regular Expressions ----------
def valid_ip_address_regex(query_ip: str) -> str:
    if V4.fullmatch(query_ip):
        return "IPv4"
    if V6.fullmatch(query_ip):
        return "IPv6"
    return "Neither"


# ---------- Approach 2: Split and Validate ⭐ ----------
def is_v4_part(p: str) -> bool:
    if not 1 <= len(p) <= 3 or not all(c in "0123456789" for c in p):  # no int() leniency
        return False
    if len(p) > 1 and p[0] == "0":
        return False  # leading zero
    return int(p) <= 255


def is_v6_part(p: str) -> bool:
    return 1 <= len(p) <= 4 and all(c in "0123456789abcdefABCDEF" for c in p)


def valid_ip_address(query_ip: str) -> str:
    if query_ip.count(".") == 3:
        parts = query_ip.split(".")  # Python keeps empty parts
        if all(is_v4_part(p) for p in parts):
            return "IPv4"
    elif query_ip.count(":") == 7:
        parts = query_ip.split(":")
        if all(is_v6_part(p) for p in parts):
            return "IPv6"
    return "Neither"


# ---------- Driver ----------
if __name__ == "__main__":
    tests = ["172.16.254.1", "2001:0db8:85a3:0:0:8A2E:0370:7334", "256.256.256.256", "1.0.1.", "01.01.01.01",
             "2001:0db8:85a3::8A2E:037j:7334", "1e1.4.5.6", "02001:0db8:85a3:0000:0000:8a2e:0370:7334", "0.0.0.0"]
    for ip in tests:
        print("regex:", valid_ip_address_regex(ip))
        print("split:", valid_ip_address(ip))
        print("---")

"""
Syntax notes (Python):
- re.fullmatch (or compiled.fullmatch) anchors at both ends; re.match only anchors the start.
- In an f-string regex, literal braces are doubled: {{3}} becomes {3}.
- str.split(sep) keeps empty fields ("1.2." -> ["1", "2", ""]); split() with no argument does not.
"""
