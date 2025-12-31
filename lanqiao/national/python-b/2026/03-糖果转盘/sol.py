# 蓝桥杯 2026 国赛 Python B 组 · C · 糖果转盘
# 环上每条相邻边要么“同色”（坏边）要么“异色”。切在某条边后，展开的一排只丢掉这条边，
# 其余相邻关系不变。因此切口漂亮当且仅当除被切边外没有坏边：
#   坏边数 0 -> 全部 N 个切口都漂亮；坏边数 1 -> 只有切在这条坏边上才漂亮；
#   坏边数 >=2 -> 任意切口至少残留一条坏边，答案 0。
# 时间复杂度 O(N)，空间 O(1)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    s = data[1].decode()
    bad = 0
    for i in range(n):
        if s[i] == s[(i + 1) % n]:
            bad += 1
    if bad == 0:
        ans = n
    elif bad == 1:
        ans = 1
    else:
        ans = 0
    print(ans)


if __name__ == "__main__":
    main()
