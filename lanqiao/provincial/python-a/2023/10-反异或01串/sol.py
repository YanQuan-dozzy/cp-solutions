# 蓝桥杯 2023 省赛 Python A 组 · J · 反异或 01 串
# 算法：反异或后得到的串一定是回文，且奇数长度时中心必为 0；回文 P 中每对「对称且恰有一个 1」的位
#       原先只需在 s 里放一个 1，故能省下 ones(P)/2 个 1。
#       答案 = T 中 1 的个数 - max{ones(P)/2}，用 Manacher 求所有回文半径 + 前缀和统计 1；复杂度 O(|T|)
import sys


def main():
    s = sys.stdin.buffer.read().strip().decode()
    n = len(s)
    pre = [0] * (n + 1)
    for i, ch in enumerate(s):
        pre[i + 1] = pre[i] + (1 if ch == '1' else 0)

    # Manacher：d1 为奇数回文半径（含中心），d2 为偶数回文半径
    d1 = [0] * n
    l, r = 0, -1
    for i in range(n):
        k = 1 if i > r else min(d1[l + r - i], r - i + 1)
        while i - k >= 0 and i + k < n and s[i - k] == s[i + k]:
            k += 1
        d1[i] = k
        k -= 1
        if i + k > r:
            l, r = i - k, i + k

    d2 = [0] * n
    l, r = 0, -1
    for i in range(n):
        k = 0 if i > r else min(d2[l + r - i + 1], r - i + 1)
        while i - k - 1 >= 0 and i + k < n and s[i - k - 1] == s[i + k]:
            k += 1
        d2[i] = k
        k -= 1
        if i + k > r:
            l, r = i - k - 1, i + k

    best = 0
    for i in range(n):
        if s[i] == '0':                       # 奇数回文的中心必须是 0
            left, right = i - d1[i] + 1, i + d1[i] - 1
            best = max(best, (pre[right + 1] - pre[left]) // 2)
        if d2[i] > 0:
            left, right = i - d2[i], i + d2[i] - 1
            best = max(best, (pre[right + 1] - pre[left]) // 2)

    print(pre[n] - best)


if __name__ == "__main__":
    main()
