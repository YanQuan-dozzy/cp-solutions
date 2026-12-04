# 蓝桥杯 2023 国赛 Python A 组 · H · 彩色二叉树
# 题意：完全二叉树（根 1，父 u//2，子 2u、2u+1）。操作 1 x y z：把与 x 距离 ≤ y 的结点染成 z；
#       操作 2 x：查询 x 的颜色（初始 0）。
# 做法：不真正展开染色球（原版 BFS 会遍历整棵树，超时）。只按时间顺序记录每次染色 (x,y,z)，
#       查询时从后往前找第一棵满足 dist(x,u) ≤ y 的染色，即最终颜色；都不满足为初始色 0。
#       距离用 depth 与 LCA 计算，单次 O(log n)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0]); q = int(data[1])
    idx = 2
    px = []
    py = []
    pz = []
    out = []
    ap = px.append
    bp = py.append
    cp = pz.append
    for _ in range(q):
        op = data[idx]
        if op == b'2':
            u = int(data[idx + 1]); idx += 2
            du = u.bit_length() - 1
            ans = 0
            for i in range(len(px) - 1, -1, -1):
                a = px[i]
                da = a.bit_length() - 1
                # LCA：先把深的提上来，再一起提
                x, dx, y2, dy = a, da, u, du
                while dx > dy:
                    x >>= 1; dx -= 1
                while dy > dx:
                    y2 >>= 1; dy -= 1
                while x != y2:
                    x >>= 1; y2 >>= 1; dx -= 1
                if da + du - 2 * dx <= py[i]:
                    ans = pz[i]
                    break
            out.append(ans)
        else:
            ap(int(data[idx + 1])); bp(int(data[idx + 2])); cp(int(data[idx + 3]))
            idx += 4

    sys.stdout.write("\n".join(map(str, out)))
    if out:
        sys.stdout.write("\n")


if __name__ == "__main__":
    main()
