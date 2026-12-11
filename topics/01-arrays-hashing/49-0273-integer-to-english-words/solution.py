"""
0273. Integer to English Words  |  Hard  |  Arrays & Hashing
Link: https://leetcode.com/problems/integer-to-english-words/

Problem: Spell a non-negative int (<= 2^31 - 1) in English words.

Examples:
  123         -> "One Hundred Twenty Three"
  12345       -> "Twelve Thousand Three Hundred Forty Five"
  1234567     -> "One Million Two Hundred Thirty Four Thousand Five Hundred Sixty Seven"
  0           -> "Zero"
  1000010     -> "One Million Ten"
  100         -> "One Hundred"
  2147483647  -> "Two Billion One Hundred Forty Seven Million Four Hundred Eighty Three Thousand Six Hundred Forty Seven"

Approaches:
  1. Recursive by largest unit    O(log n) time, O(log n) stack
  2. Chunk by thousands  ⭐       O(log n) time, O(1) space   <- go-to
"""

BELOW20 = ["", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Eleven",
           "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"]
TENS = ["", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"]


def join(words: list[str]) -> str:
    return " ".join(w for w in words if w)  # skip empty pieces: no double spaces


# ---------- Approach 1: Recursive by Largest Unit ----------
def words_rec(n: int) -> str:
    if n < 20:
        return BELOW20[n]
    if n < 100:
        return join([TENS[n // 10], words_rec(n % 10)])
    if n < 1000:
        return join([BELOW20[n // 100], "Hundred", words_rec(n % 100)])
    for unit, name in ((10**9, "Billion"), (10**6, "Million"), (1000, "Thousand")):
        if n >= unit:
            return join([words_rec(n // unit), name, words_rec(n % unit)])
    return ""


def number_to_words_recursive(num: int) -> str:
    return "Zero" if num == 0 else words_rec(num)


# ---------- Approach 2: Chunk by Thousands ⭐ ----------
def below1000(n: int) -> str:  # 0 -> "" (silent)
    hundreds = [BELOW20[n // 100], "Hundred"] if n >= 100 else []
    rest = n % 100
    tail = [BELOW20[rest]] if rest < 20 else [TENS[rest // 10], BELOW20[rest % 10]]
    return join(hundreds + tail)


def number_to_words(num: int) -> str:
    if num == 0:
        return "Zero"
    parts = []  # built from the lowest group up
    for scale in ("", "Thousand", "Million", "Billion"):
        if num == 0:
            break
        num, chunk = divmod(num, 1000)
        if chunk:  # zero group: no scale word
            parts.append(join([below1000(chunk), scale]))
    return join(parts[::-1])


# ---------- Driver ----------
if __name__ == "__main__":
    for n in [123, 12345, 1234567, 0, 1000010, 100, 2147483647]:
        print(f'recursive: "{number_to_words_recursive(n)}"')
        print(f'chunks   : "{number_to_words(n)}"')
        print("---")

"""
Syntax notes (Python):
- " ".join(w for w in words if w) drops empty strings, so spacing stays single.
- num, chunk = divmod(num, 1000) peels off the lowest three-digit group.
- parts[::-1] reverses a list (copy) to put the largest group first.
"""
