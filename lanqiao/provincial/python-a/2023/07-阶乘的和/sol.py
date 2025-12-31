# 蓝桥杯 2023 省赛 Python A 组 · G · 阶乘的和
# 算法：把相同 A_i 归并，v! 每凑够 v+1 个就进位成 (v+1)!，
#       第一次出现「凑不满」的 v 就是最大的 m；复杂度 O(n log n)
from collections import Counter
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))

    cnt = Counter(a)
    ans = min(a)
    while True:
        c = cnt.get(ans, 0)
        if c == 0:
            break
        nxt = ans + 1
        if c % nxt:          # 剩 c % nxt 个 ans!，再进位就不整除
            break
        del cnt[ans]
        cnt[nxt] = cnt.get(nxt, 0) + c // nxt
        ans = nxt
    print(ans)


if __name__ == "__main__":
    main()
