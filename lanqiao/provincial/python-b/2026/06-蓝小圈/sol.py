# 蓝桥杯 2026 省赛 Python B 组 · F · 蓝小圈
# 算法：带「到根偏移 + 根标记」的并查集，合并时用偏移抵消两边历史标记；复杂度 O((N+Q) alpha(N))
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0]); q = int(data[1])
    parent = list(range(n + 1))   # parent[x] 为并查集父亲
    off = [0] * (n + 1)           # off[x]：x 到父亲的历史标记差
    tag = [0] * (n + 1)           # tag[root]：整个连通块统一的追加活跃度
    own = [0] * (n + 1)           # own[x]：个人动态累加的活跃度

    def find(x):
        """返回 (根, x 到根的偏移和)，并做路径压缩"""
        cur = x
        acc = 0
        while parent[cur] != cur:
            acc += off[cur]
            cur = parent[cur]
        root = cur
        cur = x
        cur_acc = 0
        while parent[cur] != cur:
            nxt = parent[cur]
            w = off[cur]
            parent[cur] = root
            off[cur] = acc - cur_acc
            cur_acc += w
            cur = nxt
        return root, acc

    out = []
    p = 2
    for _ in range(q):
        op = data[p]
        if op == b"1":
            x = int(data[p + 1]); y = int(data[p + 2]); p += 3
            rx, ox = find(x)
            ry, oy = find(y)
            if rx != ry:
                # 把 ry 挂到 rx 下，用偏移抵消两边已有的 tag
                parent[ry] = rx
                off[ry] = tag[ry] - tag[rx]
        elif op == b"2":
            x = int(data[p + 1]); a = int(data[p + 2]); p += 3
            own[x] += a
        elif op == b"3":
            x = int(data[p + 1]); a = int(data[p + 2]); p += 3
            r, _ = find(x)
            tag[r] += a
        else:
            x = int(data[p + 1]); p += 2
            r, o = find(x)
            out.append(str(own[x] + o + tag[r]))

    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
