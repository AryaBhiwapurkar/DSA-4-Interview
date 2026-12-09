"""
0093. Restore IP Addresses  |  Medium  |  Backtracking
Link: https://leetcode.com/problems/restore-ip-addresses/

Problem: All valid IPv4 addresses formed by inserting 3 dots into a digit string.

Examples:
  "25525511135"   -> [255.255.11.135,255.255.111.35]
  "0000"          -> [0.0.0.0]
  "101023"        -> [1.0.10.23,1.0.102.3,10.1.0.23,10.10.2.3,101.0.2.3]
  "1111"          -> [1.1.1.1]
  "010010"        -> [0.10.0.10,0.100.1.0]
  "123"           -> []

Approaches:
  1. Three nested loops over cut lengths   O(27 n) time, O(1) extra
  2. Backtracking  ⭐                      O(81 n) time, O(n) space   <- go-to
"""


def valid_seg(seg: str) -> bool:
    if not 1 <= len(seg) <= 3:
        return False
    if len(seg) > 1 and seg[0] == "0":  # leading zero
        return False
    return int(seg) <= 255


# ---------- Approach 1: Three Nested Loops Over Cut Lengths ----------
def restore_ip_addresses_loops(s: str) -> list[str]:
    res = []
    for a in range(1, 4):
        for b in range(1, 4):
            for c in range(1, 4):
                parts = [s[:a], s[a : a + b], s[a + b : a + b + c], s[a + b + c :]]  # 4th = the rest
                if a + b + c < len(s) and all(map(valid_seg, parts)):
                    res.append(".".join(parts))
    return res


# ---------- Approach 2: Backtracking ⭐ ----------
def restore_ip_addresses(s: str) -> list[str]:
    res, parts = [], []

    def bt(start: int) -> None:
        left, rest = 4 - len(parts), len(s) - start
        if rest < left or rest > 3 * left:  # can't fit the remaining parts
            return
        if left == 0:
            res.append(".".join(parts))
            return
        for length in range(1, 4):
            seg = s[start : start + length]
            if len(seg) == length and valid_seg(seg):
                parts.append(seg)
                bt(start + length)
                parts.pop()

    bt(0)
    return res


# ---------- Driver ----------
def fmt(v: list[str]) -> str:
    return "[" + ",".join(v) + "]"


if __name__ == "__main__":
    for s in ["25525511135", "0000", "101023", "1111", "010010", "123"]:
        print("loops:", fmt(restore_ip_addresses_loops(s)))
        print("bt   :", fmt(restore_ip_addresses(s)))
        print("---")

"""
Syntax notes (Python):
- Slicing past the end just returns a shorter string, so check len(seg) == length.
- all(map(valid_seg, parts)) validates every segment in one expression.
- ".".join(parts) builds the address.
"""
