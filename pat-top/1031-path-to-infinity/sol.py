import sys

sys.setrecursionlimit(1000000)

OPCH = "*+-"


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    target = int(data[1])
    sbuf = data[2].decode()
    tbuf = data[3].decode()

    digit = [int(ch) for ch in sbuf]
    c_plus = tbuf.count('+')
    c_minus = tbuf.count('-')
    c_mul = tbuf.count('*')
    full = (1 << n) - 1
    K = (c_plus + 1) * (c_minus + 1) * (c_mul + 1)

    def code(mask, p, m, q):
        return mask * K + (p * (c_minus + 1) + m) * (c_mul + 1) + q

    states = (1 << n) * K
    U = [0] * states
    done = [False] * states
    F = [None] * states

    def solve(mask, p, m, q):
        i = code(mask, p, m, q)
        if done[i]:
            return
        done[i] = True
        F[i] = {}
        if p == c_plus and m == c_minus and q == c_mul:
            if mask == full:
                F[i][target] = 1
            return
        for j in range(n):
            if (mask >> j) & 1:
                continue
            nmask = mask | (1 << j)
            d = digit[j]
            for o in range(3):
                np, nm, nq = p, m, q
                if o == 0:
                    if q >= c_mul:
                        continue
                    nq = q + 1
                elif o == 1:
                    if p >= c_plus:
                        continue
                    np = p + 1
                else:
                    if m >= c_minus:
                        continue
                    nm = m + 1
                cid = code(nmask, np, nm, nq)
                solve(nmask, np, nm, nq)
                U[i] += U[cid]
                for w, cc in F[cid].items():
                    if o == 0:
                        if d == 0:
                            if w == 0:
                                U[i] += cc
                            continue
                        if w % d != 0:
                            continue
                        v = w // d
                    elif o == 1:
                        v = w - d
                    else:
                        v = w + d
                    F[i][v] = F[i].get(v, 0) + cc

    def count_at(mask, p, m, q, v):
        solve(mask, p, m, q)
        i = code(mask, p, m, q)
        r = U[i]
        fv = F[i].get(v)
        if fv:
            r += fv
        return r

    def pick_item(mask, val):
        for i in range(n):
            if digit[i] == val and not (mask >> i) & 1:
                return i
        return -1

    labeled = 0
    for i in range(n):
        labeled += count_at(1 << i, 0, 0, 0, digit[i])

    cnt = [0] * 10
    for d in digit:
        cnt[d] += 1
    div = 1
    for d in range(10):
        for k in range(2, cnt[d] + 1):
            div *= k

    total = labeled // div
    if total == 0:
        sys.stdout.write("0\nImpossible\n")
        return

    expr = []
    mask = 0
    p = m = q = 0
    v = 0

    for val in range(10):
        it = pick_item(mask, val)
        if it < 0:
            continue
        if count_at(1 << it, 0, 0, 0, val) > 0:
            mask |= 1 << it
            v = val
            expr.append(chr(ord('0') + val))
            break

    while len(expr) < 2 * n - 1:
        op = -1
        for o in range(3):
            if op >= 0:
                break
            if o == 0 and q >= c_mul:
                continue
            if o == 1 and p >= c_plus:
                continue
            if o == 2 and m >= c_minus:
                continue
            for val in range(10):
                it = pick_item(mask, val)
                if it < 0:
                    continue
                nv = v * val if o == 0 else (v + val if o == 1 else v - val)
                if count_at(mask | (1 << it),
                            p + (1 if o == 1 else 0),
                            m + (1 if o == 2 else 0),
                            q + (1 if o == 0 else 0), nv) > 0:
                    op = o
                    break
        expr.append(OPCH[op])
        if op == 0:
            q += 1
        elif op == 1:
            p += 1
        else:
            m += 1

        for val in range(10):
            it = pick_item(mask, val)
            if it < 0:
                continue
            nv = v * val if op == 0 else (v + val if op == 1 else v - val)
            if count_at(mask | (1 << it), p, m, q, nv) > 0:
                mask |= 1 << it
                v = nv
                expr.append(chr(ord('0') + val))
                break

    sys.stdout.write(f"{total}\n{''.join(expr)}\n")


main()
