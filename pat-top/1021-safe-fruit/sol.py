import sys

sys.setrecursionlimit(100000)

m = 0
price_ = []
comp_ = []          # comp_[v] = 与 v 可同时选的点集（int 位掩码，m ≤ 100 用 2 个 int 或大整数）

best_size = -1
best_price = 10 ** 18
cur_best = []
cur_ = []


def color_sort(P):
    rem = P
    cnt = 0
    color = 0
    col_order = []
    col_bound = []
    while rem:
        color += 1
        avail = rem
        while avail:
            v = (avail & -avail).bit_length() - 1
            avail &= ~(1 << v)
            rem &= ~(1 << v)
            avail &= ~comp_[v]
            col_order.append(v)
            col_bound.append(color)
            cnt += 1
    return col_order, col_bound


def expand(P, size, psum):
    global best_size, best_price, cur_best
    cand = bin(P).count("1")
    if size + cand < best_size:
        return
    if size + cand == best_size and psum >= best_price:
        return

    col_order, col_bound = color_sort(P)
    for i in range(len(col_order) - 1, -1, -1):
        if size + col_bound[i] < best_size:
            return
        if size + col_bound[i] == best_size and psum >= best_price:
            return
        v = col_order[i]
        cur_.append(v)
        if size + 1 > best_size or (size + 1 == best_size and psum + price_[v] < best_price):
            best_size = size + 1
            best_price = psum + price_[v]
            cur_best = cur_[:]
        expand(P & comp_[v], size + 1, psum + price_[v])
        cur_.pop()
        P &= ~(1 << v)


def main():
    global m, price_, comp_, cur_, cur_best
    data = sys.stdin.buffer.read().split()
    idx = 0
    n_tips = int(data[idx]); idx += 1
    m = int(data[idx]); idx += 1
    tips = []
    for _ in range(n_tips):
        a = int(data[idx]); idx += 1
        b = int(data[idx]); idx += 1
        tips.append((a, b))
    ids = []
    price_ = [0] * m
    for i in range(m):
        ids.append(int(data[idx])); idx += 1
        price_[i] = int(data[idx]); idx += 1

    # 按 ID 升序重编号
    order = sorted(range(m), key=lambda i: ids[i])
    ids = [ids[i] for i in order]
    price_ = [price_[i] for i in order]

    idx_of = {v: i for i, v in enumerate(ids)}
    conflict = [[False] * m for _ in range(m)]
    for a, b in tips:
        x = idx_of.get(a, -1)
        y = idx_of.get(b, -1)
        if x >= 0 and y >= 0:
            conflict[x][y] = conflict[y][x] = True

    comp_ = [0] * m
    for i in range(m):
        for j in range(m):
            if i != j and not conflict[i][j]:
                comp_[i] |= 1 << j

    P = (1 << m) - 1
    expand(P, 0, 0)

    out = sorted(ids[v] for v in cur_best)
    sys.stdout.write(f"{len(out)}\n")
    sys.stdout.write(" ".join(f"{x:03d}" for x in out) + "\n")
    sys.stdout.write(f"{best_price}\n")


main()
