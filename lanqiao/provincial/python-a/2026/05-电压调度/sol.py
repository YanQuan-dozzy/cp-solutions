# 蓝桥杯 2026 省赛 Python A 组 · E · 电压调度
# 算法：区间 +1 的最少次数 = v[0] + Σ max(0, v[i] − v[i−1])（差分正部之和）；复杂度 O(N)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    v = [int(x) for x in data[1:1 + n]]
    ans = v[0]
    for i in range(1, n):
        if v[i] > v[i - 1]:
            ans += v[i] - v[i - 1]      # 每次「抬升」都必须新开一段区间
    print(ans)


if __name__ == "__main__":
    main()
