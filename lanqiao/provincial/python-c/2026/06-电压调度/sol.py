# 蓝桥杯 2026 省赛 Python C 组 · F · 电压调度
# 算法：区间 +1 的最少次数 = v[1] + Σ max(0, v[i] − v[i−1])（差分里正增量必须单独开一天）；复杂度 O(N)
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    v = [int(x) for x in data[1:1 + n]]

    ans = v[0]
    for i in range(1, n):
        if v[i] > v[i - 1]:
            ans += v[i] - v[i - 1]
    print(ans)


if __name__ == "__main__":
    main()
