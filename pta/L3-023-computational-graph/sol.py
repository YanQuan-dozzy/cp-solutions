import sys
import math

INF = float("inf")


def _exp(x):
    try:
        return math.exp(x)
    except OverflowError:
        return INF


def _log(x):
    if x > 0.0:
        return math.log(x)
    if x == 0.0:
        return -INF
    return float("nan")


def _sin(x):
    if math.isinf(x):
        return float("nan")
    return math.sin(x)


def _cos(x):
    if math.isinf(x):
        return float("nan")
    return math.cos(x)


def put_num(x):
    """与 C++ 版 putNum 相同：llround(x*1000) 后拼成定点字符串。"""
    if not (abs(x) < 8e15):
        return "%.3f" % x
    v = x * 1000.0
    if v >= 0.0:
        s = int(math.floor(v + 0.5))
    else:
        s = -int(math.floor(-v + 0.5))
    if s == 0:
        return "0.000"
    sign = ""
    if s < 0:
        sign = "-"
        s = -s
    return "%s%d.%03d" % (sign, s // 1000, s % 1000)


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1

    typ = [0] * n
    ia = [-1] * n
    ib = [-1] * n
    val = [0.0] * n
    used = bytearray(n)

    for i in range(n):
        t = int(data[pos]); pos += 1
        typ[i] = t
        if t == 0:
            val[i] = float(data[pos]); pos += 1
        elif t <= 3:
            x = int(data[pos]); y = int(data[pos + 1]); pos += 2
            ia[i] = x
            ib[i] = y
            used[x] = 1
            used[y] = 1
        else:
            x = int(data[pos]); pos += 1
            ia[i] = x
            used[x] = 1

    out = 0
    while out < n and used[out]:
        out += 1
    if out == n:
        out = n - 1

    # 迭代 DFS：后序提交 = 拓扑序，提交时求值
    st = bytearray(n)
    order = []
    stack = [out]
    while stack:
        x = stack.pop()
        if x >= 0:
            if st[x]:
                continue
            st[x] = 1
            stack.append(~x)
            if ib[x] >= 0:
                stack.append(ib[x])
            if ia[x] >= 0:
                stack.append(ia[x])
        else:
            u = ~x
            if st[u] == 2:
                continue
            st[u] = 2
            x0 = val[ia[u]] if ia[u] >= 0 else 0.0
            t = typ[u]
            if t == 0:
                pass
            elif t == 1:
                val[u] = x0 + val[ib[u]]
            elif t == 2:
                val[u] = x0 - val[ib[u]]
            elif t == 3:
                val[u] = x0 * val[ib[u]]
            elif t == 4:
                val[u] = _exp(x0)
            elif t == 5:
                val[u] = _log(x0)
            else:
                val[u] = _sin(x0)
            order.append(u)

    g = [0.0] * n
    g[out] = 1.0
    for k in range(len(order) - 1, -1, -1):
        u = order[k]
        gu = g[u]
        if gu == 0.0:
            continue
        t = typ[u]
        if t == 1:
            g[ia[u]] += gu
            g[ib[u]] += gu
        elif t == 2:
            g[ia[u]] += gu
            g[ib[u]] -= gu
        elif t == 3:
            g[ia[u]] += gu * val[ib[u]]
            g[ib[u]] += gu * val[ia[u]]
        elif t == 4:
            g[ia[u]] += gu * val[u]
        elif t == 5:
            g[ia[u]] += gu / val[ia[u]]
        elif t == 6:
            g[ia[u]] += gu * _cos(val[ia[u]])

    lines = [put_num(val[out])]
    lines.append(" ".join(put_num(g[i]) for i in range(n) if typ[i] == 0))
    sys.stdout.write("\n".join(lines) + "\n")


main()
