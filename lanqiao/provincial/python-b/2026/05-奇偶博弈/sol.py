# 蓝桥杯 2026 省赛 Python B 组 · E · 奇偶博弈
# 算法：每堆的 SG 值在 W=1 时为 1、在 W 为大于 1 的奇数时为 0，故答案只看「1 的个数」的奇偶；复杂度 O(sum N)
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    t = int(data[0])
    p = 1
    out = []
    for _ in range(t):
        n = int(data[p]); p += 1
        cnt1 = 0
        for j in range(p, p + n):
            if data[j] == b"1":
                cnt1 += 1
        p += n
        out.append("L" if cnt1 & 1 else "Q")
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
