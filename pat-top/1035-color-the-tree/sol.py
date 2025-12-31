import sys

sys.setrecursionlimit(100000)


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    K = int(data[idx]); idx += 1
    out = []
    for _ in range(K):
        n = int(data[idx]); idx += 1
        post = [int(x) for x in data[idx:idx + n]]; idx += n

        ok = [True]
        lc = [0] * n
        rc = [0] * n

        def build(l, r):
            if l > r:
                return -1
            root = post[r]
            i = l
            while i < r and post[i] < root:
                i += 1
            for kk in range(i, r):
                if post[kk] < root:
                    ok[0] = False
            node = len(lc) if False else build.counter
            return node

        # 直接迭代式构造：用数组存
        lc_arr = [-1] * n
        rc_arr = [-1] * n

        def build2(l, r):
            # 返回节点 id；节点 id 按递归分配
            if l > r:
                return -1
            root = post[r]
            i = l
            while i < r and post[i] < root:
                i += 1
            for kk in range(i, r):
                if post[kk] < root:
                    ok[0] = False
            me = build2.counter[0]
            build2.counter[0] += 1
            left = build2(l, i - 1)
            right = build2(i, r - 1)
            lc_arr[me] = left
            rc_arr[me] = right
            return me

        build2.counter = [0]
        root = build2(0, n - 1)
        if not ok[0]:
            out.append("No")
            continue

        B = [0] * n
        R = [0] * n

        def dfs(u):
            l = lc_arr[u]
            r = rc_arr[u]
            if l >= 0:
                dfs(l)
            if r >= 0:
                dfs(r)
            if l < 0:
                any_l = 1 << 1
                black_l = 1 << 1
            else:
                any_l = B[l] | R[l]
                black_l = B[l]
            if r < 0:
                any_r = 1 << 1
                black_r = 1 << 1
            else:
                any_r = B[r] | R[r]
                black_r = B[r]
            B[u] = (any_l & any_r) << 1
            R[u] = black_l & black_r

        dfs(root)
        out.append("Yes" if B[root] else "No")

    sys.stdout.write("\n".join(out) + "\n")


main()
