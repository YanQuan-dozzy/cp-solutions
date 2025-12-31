# 蓝桥杯 2026 省赛 Python A 组 · C · 音乐节拍器
# 算法：对每种乐器的周期 p_i，把它的所有倍数时刻计数 +1，最后统计计数恰为 K 的时刻个数；复杂度 O(N·T/p)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n, T, K = int(data[0]), int(data[1]), int(data[2])
    cnt = [0] * (T + 1)
    for i in range(n):
        p = int(data[3 + i])
        for t in range(p, T + 1, p):     # 周期为 p 的乐器在 p,2p,3p,... 发声
            cnt[t] += 1
    ans = 0
    for t in range(1, T + 1):
        if cnt[t] == K:
            ans += 1
    print(ans)


if __name__ == "__main__":
    main()
