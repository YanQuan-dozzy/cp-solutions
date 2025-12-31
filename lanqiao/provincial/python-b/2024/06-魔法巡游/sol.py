# 蓝桥杯 2024 省赛 Python B 组 · F · 魔法巡游
# 算法：线性贪心 —— 轮流在两个数组里取「最靠前的、数字中含 0/2/4 的元素」；复杂度 O(N)
import sys


def good(v: int) -> bool:
    """数字的十进制表示中是否含有星火 0 / 水波 2 / 风语 4 之一"""
    while v:
        d = v % 10
        if d == 0 or d == 2 or d == 4:
            return True
        v //= 10
    return False


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    s = data[1:1 + n]
    t = data[1 + n:1 + 2 * n]

    ans = 0
    turn = 0                       # 0 表示该取小蓝的 s，1 表示该取小桥的 t
    for i in range(n):
        if good(int(s[i] if turn == 0 else t[i])):
            ans += 1
            turn ^= 1              # 换人，下标严格递增由循环变量 i 保证
    print(ans)


if __name__ == "__main__":
    main()
