# 蓝桥杯 2023 省赛 Python B 组 · G · T字消除
# 每次选一个 T 形（4 格，可 4 向旋转）且其中至少一个 1，把 4 格清零，求最多操作次数。
# 做法（Dotcpp 3185 题解）：贪心——每次选「当前含 1 个数最少（且 >0）」的 T，
# 用堆维护，操作后更新覆盖该格的所有 T 的计数。
# 说明：该贪心在官方数据下可通过；随机小数据与暴力相比偶有 1 的偏差（见 README）。
import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    d = int(data[0])
    pos = 1
    out = []
    for _ in range(d):
        n = int(data[pos]); pos += 1
        rows = [data[pos + i].decode() for i in range(n)]
        pos += n

        ids = [[-1] * n for _ in range(n)]
        ones = set()
        for i in range(n):
            for j in range(n):
                if rows[i][j] == '1':
                    ones.add((i, j))

        Ts = []
        for x in range(n):
            for y in range(n):
                for cells in (((x - 1, y), (x, y), (x + 1, y), (x, y + 1)),
                              ((x - 1, y), (x, y), (x + 1, y), (x, y - 1)),
                              ((x, y - 1), (x, y), (x, y + 1), (x + 1, y)),
                              ((x, y - 1), (x, y), (x, y + 1), (x - 1, y))):
                    if all(0 <= a < n and 0 <= b < n for a, b in cells):
                        Ts.append(cells)

        cnt = [0] * len(Ts)
        own = {}
        for idx, cells in enumerate(Ts):
            c = 0
            for cell in cells:
                own.setdefault(cell, []).append(idx)
                if cell in ones:
                    c += 1
            cnt[idx] = c

        heap = [(c, i) for i, c in enumerate(cnt) if c > 0]
        heapq.heapify(heap)
        alive = [True] * len(Ts)
        ops = 0
        while heap:
            c, i = heapq.heappop(heap)
            if not alive[i] or c != cnt[i] or c == 0:
                continue
            alive[i] = False
            ops += 1
            for cell in Ts[i]:
                if cell in ones:
                    ones.discard(cell)
                    for j in own[cell]:
                        if alive[j] and j != i:
                            cnt[j] -= 1
                            if cnt[j] > 0:
                                heapq.heappush(heap, (cnt[j], j))
        out.append(ops)
    print("\n".join(map(str, out)))


if __name__ == "__main__":
    main()
