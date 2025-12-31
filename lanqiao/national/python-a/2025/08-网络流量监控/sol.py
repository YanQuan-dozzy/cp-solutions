# 蓝桥杯 2025 国赛 Python A 组 · H · 网络流量监控
# 算法：按 '/' 切分段。'*' 匹配恰好一段，'**' 匹配零或连续多段；逐条模式与请求匹配，
# 取命中的最高风险等级，未命中输出 SAFE。复杂度 O(n·m·段长)，规模内可过。
import sys


def match(pat: str, query: str) -> bool:
    ps = pat.split('/')
    qs = query.split('/')
    wi = -1
    for i, x in enumerate(ps):
        if x == '*' or x == '**':
            wi = i
            break
    # 无通配符：段数与每一段都必须相等
    if wi == -1:
        return ps == qs
    # 单通配符：段数相等，通配位置放过，其余段相等
    if ps[wi] == '*':
        if len(ps) != len(qs):
            return False
        return all(i == wi or ps[i] == qs[i] for i in range(len(ps)))
    # 双通配符：前缀逐段相等，后缀逐段相等，中间任意段（含零段）
    pre, suf = ps[:wi], ps[wi + 1:]
    if len(qs) < len(pre) + len(suf):
        return False
    if qs[:len(pre)] != pre:
        return False
    return qs[len(qs) - len(suf):] == suf


def main() -> None:
    data = sys.stdin.buffer.read().split()
    idx = 0
    n = int(data[idx]); idx += 1
    pats = []
    for _ in range(n):
        level = int(data[idx])
        pat = data[idx + 1].decode()
        idx += 2
        pats.append((level, pat))
    m = int(data[idx]); idx += 1
    out = []
    for _ in range(m):
        query = data[idx].decode(); idx += 1
        best = -1
        for level, pat in pats:
            if match(pat, query):
                best = max(best, level)
        out.append("SAFE" if best < 0 else f"ALERT: {best}")
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
