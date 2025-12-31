# 蓝桥杯 2023 省赛 Python B 组 · E · 保险箱
# 每位可 +1/-1，跨 0/9 时向高位进位/退位，最高位进位忽略。
# 从低位到高位做 DP：状态 = 进入本位的进位 c ∈ {-1,0,1}；
# 选 t ∈ {-1,0,1} 使 (x_i + c + delta) % 10 == y_i，delta = y_i - (x_i+c) + 10*t，花费 |delta|。
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    x = data[1].decode().zfill(n)
    y = data[2].decode().zfill(n)

    INF = 10 ** 30
    dp = {0: 0}                       # 进位 -> 最小花费
    for i in range(n - 1, -1, -1):     # 从最低位开始
        nd = {}
        xi = ord(x[i]) - 48
        yi = ord(y[i]) - 48
        for c, cost in dp.items():
            cur = xi + c
            for t in (-1, 0, 1):
                delta = yi - cur + 10 * t
                nv = cost + abs(delta)
                if nv < nd.get(t, INF):
                    nd[t] = nv
        dp = nd
    print(min(dp.values()))            # 最高位的进位忽略


if __name__ == "__main__":
    main()
