"""
1024. Video Stitching  |  Medium  |  Greedy
Link: https://leetcode.com/problems/video-stitching/

Problem: Min clips [start,end] whose union covers [0,time]; -1 if impossible.

Examples:
  [[0,2],[4,6],[8,10],[1,9],[1,5],[5,9]], time=10                  -> 3
  [[0,1],[1,2]], time=5                                            -> -1
  [[0,1],[6,8],[0,2],[5,6],[0,4],[0,3],[6,7],[1,3],[4,7],[1,4],
   [2,5],[2,6],[3,4],[4,5],[5,7],[6,9]], time=9                    -> 3
  [[0,4],[2,8]], time=5                                            -> 2
  [[1,5]], time=3                                                  -> -1   (nothing at 0)

Approaches:
  1. DP over time               O(T * n) time, O(T) space
  2. Greedy jump sweep  ⭐      O(n + T) time, O(T) space   <- go-to
"""

from math import inf


# ---------- Approach 1: DP over Time ----------
def video_stitching_dp(clips: list[list[int]], time: int) -> int:
    dp = [0] + [inf] * time  # dp[t] = min clips covering [0, t]
    for t in range(1, time + 1):
        for s, e in clips:
            if s < t <= e:
                dp[t] = min(dp[t], dp[s] + 1)
    return -1 if dp[time] == inf else int(dp[time])


# ---------- Approach 2: Greedy Jump Sweep ⭐ ----------
def video_stitching(clips: list[list[int]], time: int) -> int:
    reach = [0] * time  # reach[s] = farthest end of a clip starting at s
    for s, e in clips:
        if s < time:
            reach[s] = max(reach[s], e)
    count = end = far = 0
    for t in range(time):
        far = max(far, reach[t])
        if t == end:  # current coverage ends here: must take a clip
            if far <= t:  # nothing extends past t -> gap
                return -1
            count += 1
            end = far
            if end >= time:
                break
    return count


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([[0, 2], [4, 6], [8, 10], [1, 9], [1, 5], [5, 9]], 10), ([[0, 1], [1, 2]], 5),
             ([[0, 1], [6, 8], [0, 2], [5, 6], [0, 4], [0, 3], [6, 7], [1, 3], [4, 7], [1, 4], [2, 5], [2, 6], [3, 4],
               [4, 5], [5, 7], [6, 9]], 9),
             ([[0, 4], [2, 8]], 5), ([[1, 5]], 3)]
    for c, t in tests:
        print("dp    :", video_stitching_dp(c, t))
        print("greedy:", video_stitching(c, t))
        print("---")

"""
Syntax notes (Python):
- [0] + [inf] * time builds dp with a base case in one line.
- s < t <= e is a chained comparison (both must hold).
- count = end = far = 0 initialises three ints at once (safe: ints are immutable).
"""
