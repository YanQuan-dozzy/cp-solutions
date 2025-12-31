# 蓝桥杯 2024 省赛 Python B 组 · H · 纯职业小组
# 算法：最坏情况分析 —— 每种职业先最多拿 2 人，再按「每组三人」的边际收益从 3 到 1 依次补齐；复杂度 O(n log n)
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    T = int(data[pos]); pos += 1
    out = []
    for _ in range(T):
        nt = int(data[pos]); k = int(data[pos + 1]); pos += 2
        prof = {}
        for _ in range(nt):
            a = int(data[pos]); b = int(data[pos + 1]); pos += 2
            prof[a] = prof.get(a, 0) + b        # 同职业小队合并

        if sum(v // 3 for v in prof.values()) < k:
            out.append("-1")                    # 全选也凑不满 k 组
            continue

        budget = k - 1                          # 让对手最多只能凑出 k-1 组
        base = 0                                # 每种职业先拿 min(b,2) 人
        gain3 = gain2 = gain1 = 0               # 继续加一个「三人额度」的边际收益
        for v in prof.values():
            q, r = divmod(v, 3)
            base += min(v, 2)
            if q == 0:
                continue
            if r == 2:
                gain3 += q
            elif r == 1:
                gain3 += q - 1
                gain2 += 1
            else:
                gain3 += q - 1
                gain1 += 1

        bad = base
        use = min(budget, gain3); bad += 3 * use; budget -= use
        use = min(budget, gain2); bad += 2 * use; budget -= use
        use = min(budget, gain1); bad += 1 * use; budget -= use
        out.append(str(bad + 1))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
