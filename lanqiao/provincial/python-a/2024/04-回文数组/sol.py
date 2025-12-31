# 蓝桥杯 2024 省赛 Python A 组 · D · 回文数组
# 与 2024 省赛 C/C++ C 组 E 题同题。
# 只看对称差 d_i = a_i - a_{n+1-i}；按符号分段，段内用 carry 贪心配对相邻的同向调整。
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = [0] + [int(x) for x in data[1:1 + n]]

    m = n // 2
    d = [0] * (m + 1)
    for i in range(1, m + 1):
        d[i] = a[i] - a[n + 1 - i]

    ans = 0
    i = 1
    while i <= m:
        if d[i] == 0:
            i += 1
            continue
        pos = d[i] > 0
        total = carry = matched = 0
        j = i
        while j <= m and d[j] != 0 and (d[j] > 0) == pos:
            x = abs(d[j])
            total += x
            take = min(carry, x)
            matched += take
            carry = x - take
            j += 1
        ans += total - matched
        i = j
    print(ans)


if __name__ == "__main__":
    main()
