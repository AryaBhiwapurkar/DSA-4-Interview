"""
0359. Logger Rate Limiter  |  Easy  |  Design  (Premium)
Link: https://leetcode.com/problems/logger-rate-limiter/

Problem: shouldPrintMessage(t, msg) is true iff msg wasn't printed in the
         last 10 seconds (printable again at t + 10). Timestamps are non-decreasing.

Examples:
  (1,foo) (2,bar) (3,foo) (8,bar) (10,foo) (11,foo)
    -> [null,true,true,false,false,false,true]
  (0,a) (0,a) (9,a) (10,a) (19,a) (20,a)              (same timestamp, exact gaps)
    -> [null,true,false,false,true,false,true]

Approaches:
  1. Queue + set of recent messages     O(1) amortized, O(recent) space
  2. Hash map of next allowed time  ⭐  O(1) per call, O(m) space   <- go-to
"""

from collections import deque


# ---------- Approach 1: Queue + Set of Recent Messages ----------
class LoggerQueue:
    def __init__(self) -> None:
        self.q: deque[tuple[int, str]] = deque()  # printed in the last 10 seconds
        self.recent: set[str] = set()

    def shouldPrintMessage(self, t: int, msg: str) -> bool:
        while self.q and self.q[0][0] <= t - 10:  # expired: printed 10+ seconds ago
            self.recent.discard(self.q.popleft()[1])
        if msg in self.recent:
            return False
        self.q.append((t, msg))
        self.recent.add(msg)
        return True


# ---------- Approach 2: Hash Map of Next Allowed Time ⭐ ----------
class Logger:
    def __init__(self) -> None:
        self.next_ok: dict[str, int] = {}

    def shouldPrintMessage(self, timestamp: int, message: str) -> bool:
        if timestamp < self.next_ok.get(message, 0):  # blocked calls change nothing
            return False
        self.next_ok[message] = timestamp + 10
        return True


# ---------- Driver ----------
def run(cls: type, calls: list[tuple[int, str]]) -> str:
    lg = cls()
    return "[" + ",".join(["null"] + [str(lg.shouldPrintMessage(t, m)).lower() for t, m in calls]) + "]"


if __name__ == "__main__":
    tests = [[(1, "foo"), (2, "bar"), (3, "foo"), (8, "bar"), (10, "foo"), (11, "foo")],
             [(0, "a"), (0, "a"), (9, "a"), (10, "a"), (19, "a"), (20, "a")]]
    for c in tests:
        print("queueSet:", run(LoggerQueue, c))
        print("hashMap :", run(Logger, c))
        print("---")

"""
Syntax notes (Python):
- dict.get(key, 0) returns a default without inserting the key.
- deque.popleft() is O(1); list.pop(0) would be O(n).
- set.discard(x) never raises if x is missing.
"""
