# 国际关系模型：切比雪夫距离总代价
# D(i,j) = sum_{t>=0} (n*m - f_i(t)g_j(t))，f_i(t) = 1 + min(L,t) + min(R,t)。
# 展开成 9 项闭式求和后单格 O(1)；总 O(n*m)。
# 利用 D 只依赖 {i,n-1-i} 与 {j,m-1-j}，只算左上 1/4 再镜像，减少常数。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0]); m = int(data[1])
    nm = n * m

    def P(u, v, T):
        # sum_{t=0}^{T} min(u,t)*min(v,t)，0 <= u,v <= T
        if u > v:
            u, v = v, u
        res = u * (u + 1) * (2 * u + 1) // 6
        res += u * ((u + 1 + v) * (v - u) // 2)
        res += u * v * (T - v)
        return res

    def M(x, T):
        # sum_{t=0}^{T} min(x,t)
        return x * (x + 1) // 2 + x * (T - x)

    half_n = (n + 1) // 2
    q = (m + 1) // 2

    rows = []
    for i in range(half_n):
        L = i
        R = n - 1 - i
        LR = L if L > R else R
        d = [0] * q
        for j in range(q):
            Lc = j
            Rc = m - 1 - j
            T = LR
            if Lc > T:
                T = Lc
            if Rc > T:
                T = Rc
            Nt = T + 1
            sumfg = (Nt + M(L, T) + M(R, T) + M(Lc, T) + M(Rc, T)
                     + P(L, Lc, T) + P(L, Rc, T) + P(R, Lc, T) + P(R, Rc, T))
            d[j] = Nt * nm - sumfg
        if m > 1:
            d = d + d[m - q - 1::-1]
        rows.append(d)

    out = []
    for i in range(n):
        row = rows[i if i < half_n else n - 1 - i]
        base = i * m
        svals = data[2 + base:2 + base + m]
        out.append(" ".join(str(int(svals[j]) * row[j]) for j in range(m)))
    sys.stdout.write("\n".join(out) + "\n")


main()
