# 蓝桥杯 2024 国赛 Python B 组 · C · 球衣号码
# 算法：被指定为队长的球员集合为 S，球员 i 在队长 c 那一轮的号码为 |i-c|；
# 对固定 i，max_c |i-c| = max(i - min(S), max(S) - i)。只需维护队长编号的左右极值，O(n)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    caps = [int(x) for x in data[2:2 + m]]
    lo, hi = min(caps), max(caps)
    ans = [str(max(i - lo, hi - i)) for i in range(1, n + 1)]
    sys.stdout.write(" ".join(ans))


if __name__ == "__main__":
    main()
