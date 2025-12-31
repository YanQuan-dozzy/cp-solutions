// =====================================================================
//  PTA 2022 GPLT 天梯赛 L3-024 Oriol和David   （深度优化版）
// ---------------------------------------------------------------------
//  与 sol.cpp 逐字节一致的前提：随机数序列与浮点表达式顺序完全不变。
//  因此 rng 仍是 mt19937(1234567)，std::shuffle 与每个 rng() 调用的位置、
//  次数、求值顺序均与 sol.cpp 一字不差（含 perturb 里 swap 那一行的实参
//  求值顺序——原样照抄同一表达式，编译器生成的次序自然相同）。
//  优化只动"算"的部分：
//    ① 每组先建 22×22 距离表（20 个点 + 两个起点），内层 dis() 全部变成
//       一次表查询。表的元素用与 sol.cpp 完全相同的式子
//       sqrt(dx*dx+dy*dy) 逐位相同，故所有 better() 决策与原来逐位一致。
//    ② 路线由 vector<int> 换成定长数组 Route（容量 20），热循环里零分配；
//       2-opt* 的前缀/后缀和数组也改静态，不再每轮 4 次 vector 构造。
//    ③ twoOpt 里 r[i] 相关的量在 j 循环外提出（原式每个 j 都重算同一值）。
//    ④ 输入 fread 全量 + 手写整数解析，输出手写整数到缓冲再一次 fwrite。
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

struct Pt { double x, y; };

static const int NP = 22;                 // 0..19 组内点，20/21 两人起点
static double DD[NP][NP];

struct Route { int v[20]; int k; };

struct Sol {
    Route o, d;                           // 两人各自访问的点序列
    double lo = 0, ld = 0;                // 两人路线长度
    double mk() const { return max(lo, ld); }
};

// 一条路线的总长度（从 st 出发依次访问 r）
static double routeLen(int st, const Route& r) {
    double s = 0; int cur = st;
    for (int i = 0; i < r.k; ++i) { s += DD[cur][r.v[i]]; cur = r.v[i]; }
    return s;
}

// 单条路线内的 2-opt（完整复原 sol.cpp 的扫描顺序与首次改进即接受）
static void twoOpt(int st, Route& r) {
    bool improved = true;
    while (improved) {
        improved = false;
        int k = r.k;
        for (int i = 0; i < k && !improved; ++i) {
            int pi = (i == 0 ? st : r.v[i - 1]);
            for (int j = i + 1; j < k; ++j) {
                double olde = DD[pi][r.v[i]];
                double newe = DD[pi][r.v[j]];
                if (j + 1 < k) {
                    olde += DD[r.v[j]][r.v[j + 1]];
                    newe += DD[r.v[i]][r.v[j + 1]];
                }
                if (newe + 1e-9 < olde) {
                    reverse(r.v + i, r.v + j + 1);
                    improved = true;
                    break;
                }
            }
        }
    }
}

static void routeInsert(Route& r, int pos, int x) {
    for (int i = r.k; i > pos; --i) r.v[i] = r.v[i - 1];
    r.v[pos] = x; ++r.k;
}
static void routeErase(Route& r, int pos) {
    for (int i = pos; i + 1 < r.k; ++i) r.v[i] = r.v[i + 1];
    --r.k;
}

static double insCost(int st, const Route& r, int pos, int x) {
    int prev = (pos == 0 ? st : r.v[pos - 1]);
    if (pos == r.k) return DD[prev][x];
    int nxt = r.v[pos];
    return DD[prev][x] + DD[x][nxt] - DD[prev][nxt];
}

static double lenAfterRemove(const Route& r, int st, int idx, double curLen) {
    int k = r.k;
    int prev = (idx == 0 ? st : r.v[idx - 1]);
    int cur = r.v[idx];
    double olde = DD[prev][cur];
    double newe = 0;
    if (idx + 1 < k) {
        int nxt = r.v[idx + 1];
        olde += DD[cur][nxt];
        newe += DD[prev][nxt];
    }
    return curLen - olde + newe;
}

// 更优判定：先比 makespan，再比总长
static inline bool better(double m, double s, double bm, double bs) {
    if (m + 1e-9 < bm) return true;
    if (fabs(m - bm) <= 1e-9 && s + 1e-9 < bs) return true;
    return false;
}

// 随机顺序 + 交错贪心插入得到初始解
static Sol buildInit(int so, int sd, mt19937& rng) {
    vector<int> ord(20);
    iota(ord.begin(), ord.end(), 0);
    shuffle(ord.begin(), ord.end(), rng);

    Sol a; a.o.k = 0; a.d.k = 0;
    for (int x : ord) {
        double bm = 1e100, bs = 1e100;
        int who = -1, pos = -1;

        for (int q = 0; q <= a.o.k; ++q) {
            double nlo = a.lo + insCost(so, a.o, q, x);
            double nm = max(nlo, a.ld), ns = nlo + a.ld;
            if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; who = 0; pos = q; }
        }
        for (int q = 0; q <= a.d.k; ++q) {
            double nld = a.ld + insCost(sd, a.d, q, x);
            double nm = max(a.lo, nld), ns = a.lo + nld;
            if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; who = 1; pos = q; }
        }

        if (who == 0) routeInsert(a.o, pos, x);
        else routeInsert(a.d, pos, x);
        a.lo = routeLen(so, a.o);
        a.ld = routeLen(sd, a.d);
    }
    return a;
}

static double preO[21], sufO[21], preD[21], sufD[21];
static double oPart[21], dPart[21];
static int oPrev[21], oNext[21], dPrev[21], dNext[21];

// 局部搜索：2-opt + 跨路线单点搬移 + 跨路线交换 + 2-opt* 后缀交换
static void localSearch(Sol& a, int so, int sd) {
    twoOpt(so, a.o);
    twoOpt(sd, a.d);
    a.lo = routeLen(so, a.o);
    a.ld = routeLen(sd, a.d);

    int it = 0;
    while (it++ < 400) {
        double bm = a.mk(), bs = a.lo + a.ld;
        int typ = -1, ai = -1, ap = -1, bj = -1;

        // O -> D 单点搬移（prev 顺着 q 走，省掉 r[q-1] 的重复访存）
        for (int i = 0; i < a.o.k; ++i) {
            double nlo = lenAfterRemove(a.o, so, i, a.lo);
            int x = a.o.v[i], prev = sd, kd = a.d.k;
            for (int q = 0; q <= kd; ++q) {
                double nld;
                if (q < kd) { int nxt = a.d.v[q]; nld = a.ld - DD[prev][nxt] + DD[prev][x] + DD[x][nxt]; prev = nxt; }
                else nld = a.ld + DD[prev][x];
                double nm = max(nlo, nld), ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 0; ai = i; ap = q; }
            }
        }
        // D -> O 单点搬移
        for (int j = 0; j < a.d.k; ++j) {
            double nld = lenAfterRemove(a.d, sd, j, a.ld);
            int x = a.d.v[j], prev = so, ko0 = a.o.k;
            for (int q = 0; q <= ko0; ++q) {
                double nlo;
                if (q < ko0) { int nxt = a.o.v[q]; nlo = a.lo - DD[prev][nxt] + DD[prev][x] + DD[x][nxt]; prev = nxt; }
                else nlo = a.lo + DD[prev][x];
                double nm = max(nlo, nld), ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 1; ai = j; ap = q; }
            }
        }
        // 跨路线单点交换：把"不随对方点变化"的旧代价 curLen-olde 提到内层之外
        int ko = a.o.k, kd = a.d.k;
        for (int i = 0; i < ko; ++i) {
            int prev = (i == 0 ? so : a.o.v[i - 1]);
            int oldp = a.o.v[i];
            double olde = DD[prev][oldp];
            int nxt = -1;
            if (i + 1 < ko) { nxt = a.o.v[i + 1]; olde += DD[oldp][nxt]; }
            oPart[i] = a.lo - olde; oPrev[i] = prev; oNext[i] = nxt;
        }
        for (int j = 0; j < kd; ++j) {
            int prev = (j == 0 ? sd : a.d.v[j - 1]);
            int oldp = a.d.v[j];
            double olde = DD[prev][oldp];
            int nxt = -1;
            if (j + 1 < kd) { nxt = a.d.v[j + 1]; olde += DD[oldp][nxt]; }
            dPart[j] = a.ld - olde; dPrev[j] = prev; dNext[j] = nxt;
        }
        for (int i = 0; i < ko; ++i) {
            int xo = a.o.v[i], opr = oPrev[i], onx = oNext[i];
            for (int j = 0; j < kd; ++j) {
                int xd = a.d.v[j];
                double nlo = oPart[i] + DD[opr][xd];
                if (onx >= 0) nlo += DD[xd][onx];
                double nld = dPart[j] + DD[dPrev[j]][xo];
                if (dNext[j] >= 0) nld += DD[xo][dNext[j]];
                double nm = max(nlo, nld), ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 2; ai = i; bj = j; }
            }
        }

        // 2-opt*：交换两条路线的后缀，用前缀/后缀和 O(1) 计算新长度
        preO[0] = sufO[ko] = 0;
        for (int i = 0; i < ko; ++i) {
            int prev = (i == 0 ? so : a.o.v[i - 1]);
            preO[i + 1] = preO[i] + DD[prev][a.o.v[i]];
        }
        for (int i = ko - 1; i >= 0; --i)
            sufO[i] = sufO[i + 1] + (i + 1 < ko ? DD[a.o.v[i]][a.o.v[i + 1]] : 0.0);
        preD[0] = sufD[kd] = 0;
        for (int j = 0; j < kd; ++j) {
            int prev = (j == 0 ? sd : a.d.v[j - 1]);
            preD[j + 1] = preD[j] + DD[prev][a.d.v[j]];
        }
        for (int j = kd - 1; j >= 0; --j)
            sufD[j] = sufD[j + 1] + (j + 1 < kd ? DD[a.d.v[j]][a.d.v[j + 1]] : 0.0);

        for (int i = 0; i <= ko; ++i) {
            int lastO = (i == 0 ? so : a.o.v[i - 1]);
            for (int j = 0; j <= kd; ++j) {
                if ((i == ko && j == kd) || (i == 0 && j == 0)) continue;
                double nlo, nld;
                if (j == kd) nlo = preO[i];
                else nlo = preO[i] + DD[lastO][a.d.v[j]] + sufD[j];
                if (i == ko) nld = preD[j];
                else {
                    int lastD = (j == 0 ? sd : a.d.v[j - 1]);
                    nld = preD[j] + DD[lastD][a.o.v[i]] + sufO[i];
                }
                double nm = max(nlo, nld), ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 3; ai = i; bj = j; }
            }
        }

        if (typ == -1) break;

        if (typ == 0) {
            int x = a.o.v[ai];
            routeErase(a.o, ai);
            routeInsert(a.d, ap, x);
        } else if (typ == 1) {
            int x = a.d.v[ai];
            routeErase(a.d, ai);
            routeInsert(a.o, ap, x);
        } else if (typ == 2) {
            swap(a.o.v[ai], a.d.v[bj]);
        } else {
            int no[20], nd[20];
            int lo2 = 0, ld2 = 0;
            for (int t = 0; t < ai; ++t) no[lo2++] = a.o.v[t];
            for (int t = bj; t < kd; ++t) no[lo2++] = a.d.v[t];
            for (int t = 0; t < bj; ++t) nd[ld2++] = a.d.v[t];
            for (int t = ai; t < ko; ++t) nd[ld2++] = a.o.v[t];
            memcpy(a.o.v, no, sizeof(int) * lo2); a.o.k = lo2;
            memcpy(a.d.v, nd, sizeof(int) * ld2); a.d.k = ld2;
        }

        twoOpt(so, a.o);
        twoOpt(sd, a.d);
        a.lo = routeLen(so, a.o);
        a.ld = routeLen(sd, a.d);
    }
}

// ILS 扰动：反转子段 / 跨路线搬一点 / 跨路线交换一点
// 注意：每个 rng() 调用的位置、次数、先后必须与 sol.cpp 完全一致。
static void perturb(Sol& a, mt19937& rng) {
    int mode = rng() % 3;
    if (mode == 0) {
        Route& r = (rng() & 1) ? a.o : a.d;
        int k = r.k;
        if (k >= 4) {
            int i = rng() % k, j = rng() % k;
            if (i > j) swap(i, j);
            if (i < j) reverse(r.v + i, r.v + j + 1);
        }
    } else if (mode == 1) {
        if (a.o.k > 1) {
            int i = rng() % a.o.k;
            int x = a.o.v[i];
            routeErase(a.o, i);
            int q = rng() % (a.d.k + 1);
            routeInsert(a.d, q, x);
        }
    } else {
        if (a.o.k && a.d.k)
            swap(a.o.v[rng() % a.o.k], a.d.v[rng() % a.d.k]);
    }
}

/* ---------------- I/O ---------------- */
static char ibuf[1 << 16];
static char obuf[1 << 16];
static char *ip = ibuf, *iend = ibuf;
static int olen = 0;

static inline int gc() {
    if (ip == iend) {
        iend = ibuf + fread(ibuf, 1, sizeof(ibuf), stdin);
        ip = ibuf;
        if (ip == iend) return -1;
    }
    return *ip++;
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v * sgn;
}
static inline void putInt(int v) {
    if (olen + 16 > (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    if (v == 0) { obuf[olen++] = '0'; return; }
    char t[12]; int n = 0;
    if (v < 0) { obuf[olen++] = '-'; v = -v; }
    while (v) { t[n++] = (char)('0' + v % 10); v /= 10; }
    while (n) obuf[olen++] = t[--n];
}
static inline void putCh(char c) {
    if (olen + 16 > (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    obuf[olen++] = c;
}

int main() {
    int T = readInt();
    if (T <= 0) return 0;
    mt19937 rng(1234567);                 // 固定种子，与 sol.cpp 相同

    static Pt gp[20][20];

    while (T--) {
        for (int g = 0; g < 20; ++g)
            for (int i = 0; i < 20; ++i) {
                gp[g][i].x = (double)readInt();
                gp[g][i].y = (double)readInt();
            }

        Pt so{7, 7}, sd{8, 8};

        putInt(20); putCh('\n');       // 与 sol.cpp 一样：先输出组数，再逐组输出

        for (int g = 0; g < 20; ++g) {
            // 建立 22×22 距离表：式子与 sol.cpp 的 dis() 逐字相同 -> 逐位相同
            double px[NP], py[NP];
            for (int i = 0; i < 20; ++i) { px[i] = gp[g][i].x; py[i] = gp[g][i].y; }
            px[20] = so.x; py[20] = so.y;
            px[21] = sd.x; py[21] = sd.y;
            for (int i = 0; i < NP; ++i)
                for (int j = i; j < NP; ++j) {
                    double dx = px[i] - px[j], dy = py[i] - py[j];
                    double d = sqrt(dx * dx + dy * dy);
                    DD[i][j] = d; DD[j][i] = d;
                }

            Sol best;
            best.o.k = best.d.k = 0;
            best.lo = best.ld = 1e100;
            for (int r = 0; r < 32; ++r) {
                Sol cur = buildInit(20, 21, rng);
                localSearch(cur, 20, 21);
                if (better(cur.mk(), cur.lo + cur.ld, best.mk(), best.lo + best.ld))
                    best = cur;
            }
            for (int t = 0; t < 32; ++t) {
                Sol cand = best;
                perturb(cand, rng);
                localSearch(cand, 20, 21);
                if (better(cand.mk(), cand.lo + cand.ld, best.mk(), best.lo + best.ld))
                    best = cand;
            }

            // 输出本题这一组的结果
            putInt(best.o.k); putCh(' '); putInt(best.d.k); putCh('\n');
            for (int i = 0; i < best.o.k; ++i) { if (i) putCh(' '); putInt(best.o.v[i]); }
            putCh('\n');
            for (int i = 0; i < best.d.k; ++i) { if (i) putCh(' '); putInt(best.d.v[i]); }
            putCh('\n');

            // 下一组从本组两人的终点出发
            if (best.o.k) { so = gp[g][best.o.v[best.o.k - 1]]; }
            if (best.d.k) { sd = gp[g][best.d.v[best.d.k - 1]]; }
        }
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
