import sys


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    n = int(data[idx]); idx += 1
    projs = []
    for _ in range(n):
        p = int(data[idx]); idx += 1
        l = int(data[idx]); idx += 1
        d = int(data[idx]); idx += 1
        projs.append((p, l, d))
    projs.sort(key=lambda x: x[2])          # 按截止日升序

    # dp: 有序的稀疏状态列表 [(t, val)]，按 t 升序，且 val 严格递增（支配剪枝后）
    dp = [(0, 0)]
    for p, l, d in projs:
        ndp = dict(dp)
        for t, val in dp:
            if t + l <= d:
                nt = t + l
                nv = val + p
                if ndp.get(nt, -10 ** 30) < nv:
                    ndp[nt] = nv
        items = sorted(ndp.items())
        pruned = []
        best = -10 ** 30
        for t, val in items:
            if pruned and val <= best:
                continue
            best = val
            pruned.append((t, val))
        dp = pruned

    ans = max((v for _, v in dp), default=0)
    sys.stdout.write(str(max(ans, 0)) + "\n")


main()
