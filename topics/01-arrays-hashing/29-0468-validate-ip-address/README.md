---
number: 468
title: Validate IP Address
difficulty: Medium
topic: Arrays & Hashing
pattern: Split on the separator, validate each part
link: https://leetcode.com/problems/validate-ip-address/
lists: [Interview Extras]
followup_of: []
related: ["0093 Restore IP Addresses", "0065 Valid Number"]
---

# 0468. Validate IP Address

## ⚡ 30-Second Summary
**Pattern:** String parsing: split, then check every part against the rules
**Key insight:** Decide the family by the separator. IPv4: exactly 4 parts split on `.`, each 1–3 decimal digits, value ≤ 255, no leading zero unless the part is exactly "0". IPv6: exactly 8 parts split on `:`, each 1–4 hex digits. The trap is the split itself: it must **keep empty parts**, so "1.2.3." or "::" fail because of an empty part.
**Go-to:** Split and validate, O(n) time, O(n) space

## Problem
Given a string, return "IPv4" if it's a valid IPv4 address, "IPv6" if it's a valid IPv6 address, and "Neither" otherwise. [LeetCode](https://leetcode.com/problems/validate-ip-address/)

**Examples:**
```
Input:  queryIP = "172.16.254.1"
Output: "IPv4"
Why:    Four decimal parts, each 0..255, no leading zeros.

Input:  queryIP = "2001:0db8:85a3:0:0:8A2E:0370:7334"
Output: "IPv6"
Why:    Eight hex groups of 1-4 digits; case and leading zeros are fine in IPv6.

Input:  queryIP = "256.256.256.256"
Output: "Neither"
Why:    256 is above 255.
```

**Constraints:**
- Length ≤ 50; only letters, digits, '.' and ':'.
- No "::" shorthand: IPv6 here always has exactly 8 groups.

## Hints
<details><summary>Hint 1</summary>
How do you tell which family to test for before validating anything?
</details>
<details><summary>Hint 2</summary>
Split on the separator. What must be true of the number of parts, and what can make a single part invalid?
</details>
<details><summary>Hint 3</summary>
IPv4 part: 1-3 chars, all digits, no leading '0' unless the part is "0", value ≤ 255. IPv6 part: 1-4 chars, all hex. Make sure your split keeps empty strings.
</details>

## Clarifying Questions
- Is the IPv6 "::" compression allowed? (No.)
- Are uppercase hex letters allowed? (Yes.)
- Are leading zeros allowed? (Not in IPv4, yes in IPv6, e.g. "0db8".)

## Example Walkthrough
"172.16.254.1": contains '.', split → ["172","16","254","1"]: 4 parts, all digits, no leading zeros, all ≤ 255 → "IPv4". "256.256.256.256": first part 256 > 255 → "Neither".

## Approaches

### 1. Regular Expressions: O(n) time, O(1) space
IPv4 part: `(25[0-5]|2[0-4]\d|1\d\d|[1-9]\d|\d)`, repeated 4 times with dots. IPv6: `[0-9a-fA-F]{1,4}` repeated 8 times with colons. Short, but easy to get subtly wrong under pressure.

### 2. Split and Validate ⭐ Go-to: O(n) time, O(n) space
Split on the right separator (keeping empty parts), check the part count, then check each part.
**Why it's the go-to:** every rule is explicit and easy to explain; no regex edge cases.

## Dry Run (Approach 2)
"01.01.01.01".

| part | length ok | digits | leading zero? | verdict |
|------|-----------|--------|---------------|---------|
| "01" | ✔ | ✔ | yes, and length > 1 | **invalid** |

→ "Neither".

## Edge Case Check
- Trailing separator "1.0.1." → empty last part → "Neither". ✅
- "1e1.4.5.6" → 'e' isn't a digit → "Neither". ✅
- IPv6 group of 5 digits "02001:…" → "Neither". ✅
- Mixed separators → "Neither". ✅

## ⚠️ Pitfalls
- **Python `split` vs C++ `getline`:** Python keeps empty parts; a C++ `getline` loop drops the trailing empty one ("1.2.3.4." would pass). Split by hand.
- **`int()` / `stoi` leniency:** they accept "+1", " 1" or overflow; check the characters first.
- **Leading zeros:** forbidden in IPv4 parts ("01"), allowed in IPv6 groups ("0db8").

## 🎯 What the Interviewer Wants
- Careful, complete rule handling without missing edge cases.
- Clean helper functions per address family.

## Follow-ups
- **Generate all valid IPv4 addresses from digits:** [LC 0093 Restore IP Addresses](../../10-backtracking/12-0093-restore-ip-addresses/)
- **Harder validation rules:** LC 0065 Valid Number (not added yet)
- **Ranges of addresses:** LC 0751 IP to CIDR (not added yet)
