# 蓝桥杯 2022 省赛 Python B 组 · F · 消除游戏
# 算法：双链表维护存活字符 + 按轮次删除边缘字符（删除后只把受影响的邻居入队）；复杂度 O(|S|)
import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        print("EMPTY")
        return
    s = data[0].decode()
    n = len(s)
    nxt = list(range(1, n + 1))            # n 是右哨兵
    prv = list(range(-1, n - 1))           # -1 是左哨兵
    alive = bytearray(b"\x01" * n)
    mark = bytearray(n)
    inq = bytearray(b"\x01" * n)
    dq = deque(range(n))

    while True:
        cur = []
        while dq:                          # 本轮待检查的位置（只标记，不删除）
            x = dq.popleft()
            inq[x] = 0
            if not alive[x]:
                continue
            l, r = prv[x], nxt[x]
            if l < 0 or r >= n:
                continue
            if s[x] == s[l]:               # S_i == S_{i-1} 且 S_i != S_{i+1}
                if s[x] != s[r]:
                    for y in (x, r):
                        if not mark[y]:
                            mark[y] = 1
                            cur.append(y)
            elif s[x] == s[r]:             # S_i != S_{i-1} 且 S_i == S_{i+1}
                for y in (l, x):
                    if not mark[y]:
                        mark[y] = 1
                        cur.append(y)
        if not cur:
            break
        for y in cur:                      # 统一删除本轮标记的字符
            mark[y] = 0
            alive[y] = 0
            l, r = prv[y], nxt[y]
            if l >= 0:
                nxt[l] = r
                if not inq[l]:
                    inq[l] = 1
                    dq.append(l)           # 邻居可能形成新的边缘字符
            if r < n:
                prv[r] = l
                if not inq[r]:
                    inq[r] = 1
                    dq.append(r)

    res = "".join(s[i] for i in range(n) if alive[i])
    print(res if res else "EMPTY")


if __name__ == "__main__":
    main()
