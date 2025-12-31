# 蓝桥杯 2025 省赛 Python A 组 · E · 倒水
# 算法：颜色只在 mod k 的同余类内互通，且水只能往后流，取每个同余类各前缀均值的下取整最小值；复杂度 O(n)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    a = list(map(int, data[2:2 + n]))

    ans = 10 ** 18
    for r in range(k):
        s = 0
        cnt = 0
        for i in range(r, n, k):
            s += a[i]
            cnt += 1
            v = s // cnt          # 前 cnt 个瓶子只能自己分配
            if v < ans:
                ans = v
    print(ans)


if __name__ == "__main__":
    main()
