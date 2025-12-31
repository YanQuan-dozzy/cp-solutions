# 蓝桥杯 2026 国赛 Python B 组 · D · 贴纸册交换
# 顺序模拟：未收集过就贴入；已收集则得 1 张交换券，券数满 K 立刻兑换当前编号最小且未收集的贴纸。
# 用一个只增不减的指针 mex 记录“当前可能的最小编号”，避免每次兑换都从 1 重新扫描。
# 时间复杂度 O(N + M)，空间 O(N)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    k = int(data[2])
    a = list(map(int, data[3:3 + m]))

    collected = [False] * (n + 1)
    coupons = 0
    mex = 1
    got = 0

    for x in a:
        if collected[x]:
            coupons += 1
            if coupons == k:
                # 兑换编号最小且尚未收集的贴纸
                while mex <= n and collected[mex]:
                    mex += 1
                if mex <= n:
                    collected[mex] = True
                    got += 1
                coupons = 0
        else:
            collected[x] = True
            got += 1

    print(got)


if __name__ == "__main__":
    main()
