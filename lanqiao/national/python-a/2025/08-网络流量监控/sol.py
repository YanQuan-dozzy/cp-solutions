# 蓝桥杯 2025 国赛 Python A 组 · H · 网络流量监控
# 算法：按 '/' 切分段，模式与请求逐段比较；'*' 占一段任意、'**' 占零到多段。
#   模式切分一次预存，请求也只切一次，避免逐条模式重复 split（这是原版超时的原因）。
# 风险等级取命中模式的最高值，未命中输出 SAFE。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    idx = 0
    n = int(data[idx]); idx += 1
    pats = []
    for _ in range(n):
        level = int(data[idx])
        raw = data[idx + 1].decode()
        idx += 2
        segs = raw.split('/')
        has_star = '*' in segs
        has_double = '**' in segs
        widx = len(segs) - 1 - segs[::-1].index('**') if has_double else -1
        pats.append((level, segs, has_star, has_double, widx))

    m = int(data[idx]); idx += 1
    out = []
    for _ in range(m):
        qs = data[idx].decode().split('/'); idx += 1
        qn = len(qs)
        best = -1
        for level, segs, has_star, has_double, widx in pats:
            if not has_star and not has_double:
                ok = len(segs) == qn and all(segs[i] == qs[i] for i in range(qn))
            elif has_star and not has_double:
                ok = len(segs) == qn and all(segs[i] == '*' or segs[i] == qs[i] for i in range(qn))
            else:
                left = widx
                right = len(segs) - widx - 1
                ok = qn >= left + right
                if ok:
                    for i in range(left):
                        if segs[i] != qs[i]:
                            ok = False
                            break
                if ok:
                    for i in range(right):
                        if segs[len(segs) - 1 - i] != qs[qn - 1 - i]:
                            ok = False
                            break
            if ok and level > best:
                best = level
        out.append("SAFE" if best < 0 else f"ALERT: {best}")

    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
