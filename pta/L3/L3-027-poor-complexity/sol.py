import sys

MOD = 998244353


def solve_group(n, L, occ, inv_pw, pwmn):
    pats = []          # 每个状态的规范形
    ncls = []
    trans = []         # 每个状态：shift -> 新 id
    ids = {}

    def intern(s):
        got = ids.get(s)
        if got is not None:
            return got
        sid = len(pats)
        pats.append(s)
        ids[s] = sid
        ncls.append(sum(1 for i in range(L) if s[i] == i))
        trans.append({})
        return sid

    full = tuple(range(L))
    full_id = intern(full)

    t = len(occ)
    dp = [dict() for _ in range(t)]
    ans = 0

    for j in range(t):
        dj = dp[j]
        dj[full_id] = (dj.get(full_id, 0) + pwmn) % MOD
        ans = (ans + sum(dj.values())) % MOD

        for k in range(j + 1, t):
            d = occ[k] - occ[j]
            dcov = L if L < d else d
            dk = dp[k]
            if d >= L:
                g = (MOD - inv_pw[L]) % MOD
                for sid, val in dj.items():
                    dk[sid] = (dk.get(sid, 0) + val * g) % MOD
            else:
                for sid, val in dj.items():
                    tb = trans[sid]
                    ns = tb.get(d)
                    if ns is None:
                        s = list(pats[sid])
                        for i in range(L - d):
                            a = s[i]
                            b = s[i + d]
                            if a == b:
                                continue
                            if a > b:
                                a, b = b, a
                            for kk in range(L):
                                if s[kk] == b:
                                    s[kk] = a
                        ns = intern(tuple(s))
                        trans[sid][d] = ns
                    merged = ncls[sid] - ncls[ns]
                    g = (MOD - inv_pw[dcov] * inv_pw[merged] % MOD) % MOD
                    dk[ns] = (dk.get(ns, 0) + val * g) % MOD
    return ans


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    T = int(data[p]); p += 1
    out = []
    for _ in range(T):
        n = int(data[p]); m = int(data[p + 1]); p += 2
        x = [int(data[p + i]) for i in range(n)]
        p += n

        pwM = [1] * (n + 1)
        for i in range(1, n + 1):
            pwM[i] = pwM[i - 1] * (m % MOD) % MOD
        invM = pow(m % MOD, MOD - 2, MOD)
        inv_pw = [1] * (n + 2)
        for i in range(1, n + 2):
            inv_pw[i] = inv_pw[i - 1] * invM % MOD

        vals = sorted(set(x))
        idx = {v: i for i, v in enumerate(vals)}
        r = [idx[v] for v in x]

        groups = {}
        for a in range(n):
            cur = []
            for b in range(a, n):
                cur.append(r[b])
                groups.setdefault(tuple(cur), []).append(a)

        ans = 0
        for key, occ in groups.items():
            ans = (ans + solve_group(n, len(key), occ, inv_pw, pwM[n])) % MOD
        out.append(str(ans))

    sys.stdout.write("\n".join(out) + "\n")


main()
