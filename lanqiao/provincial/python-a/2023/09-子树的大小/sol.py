# 蓝桥杯 2023 省赛 Python A 组 · I · 子树的大小
# 算法：完全 m 叉树层序编号下，结点 u 的孩子是 (u-1)·m+2 … (u-1)·m+m+1；
#       第 d 层属于该子树的结点是连续区间 [lo, hi]，递推 lo' = (lo-1)·m+2、hi' = hi·m+1，
#       该层贡献 min(hi, n) - lo + 1，直到 lo > n；复杂度 O(log_m n) / 组
# 与 lanqiao/provincial/cpp-c/2023/10-子树的大小 同题，算法一致
import sys


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    t = data[0]
    out = []
    for i in range(t):
        n, m, k = data[1 + 3 * i], data[2 + 3 * i], data[3 + 3 * i]
        lo = hi = k
        total = 0
        while lo <= n:
            total += min(hi, n) - lo + 1
            lo = (lo - 1) * m + 2
            hi = hi * m + 1
        out.append(str(total))
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
