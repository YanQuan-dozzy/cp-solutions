# 蓝桥杯 2026 省赛 Python C 组 · H · 双人成行
# 算法：行列独立。一维上最终位置是 f(x) = clamp(x + s, lo, hi)，用 (s, lo, hi) 一次扫描表示；
#       有序初始位置对落在同一格 = Σ(行终点计数²) · Σ(列终点计数²) − N·M（两人起点相同的情况）；
#       复杂度 O(|S| + N + M)
import sys


def solve1d(lim: int, s: str, neg: str, pos: str) -> int:
    """一维：lim 个位置，按序列移动（neg 向 1、pos 向 lim），返回 Σ(终点计数)²。"""
    shift = 0
    lo, hi = 1, lim
    for c in s:
        if c == neg:                        # 向 1 走，越界就停在 1
            shift -= 1
            if lo > 1:
                lo -= 1
            if hi > 1:
                hi -= 1
        elif c == pos:                      # 向 lim 走，越界就停在 lim
            shift += 1
            if lo < lim:
                lo += 1
            if hi < lim:
                hi += 1
    cnt = [0] * (lim + 2)
    for x in range(1, lim + 1):
        y = x + shift
        if y < lo:
            y = lo
        elif y > hi:
            y = hi
        cnt[y] += 1
    return sum(c * c for c in cnt)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n, m = int(data[0]), int(data[1])
    s = data[2].decode()

    row = solve1d(n, s, "U", "D")
    col = solve1d(m, s, "L", "R")
    print(row * col - n * m)


if __name__ == "__main__":
    main()
