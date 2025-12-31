# 蓝桥杯 2025 省赛 Python B 组 · E · A · B Problem
# 算法：设 s = Xa*Xb、t = Ya*Yb，s 的拆法数为约数个数 d(s)，
#       答案 = sum_{s+t<=L} d(s)*d(t) = sum_s d(s)*D(L-s)，D 为 d 的前缀和；复杂度 O(L log L)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    L = int(data[0])

    d = [0] * (L + 1)                 # d[i] = i 的约数个数
    for i in range(1, L + 1):
        for j in range(i, L + 1, i):
            d[j] += 1

    pre = [0] * (L + 1)               # pre[i] = d[1] + ... + d[i]
    run = 0
    for i in range(1, L + 1):
        run += d[i]
        pre[i] = run

    ans = 0
    for s in range(1, L):             # t 至少为 1
        ans += d[s] * pre[L - s]
    print(ans)


if __name__ == "__main__":
    main()
