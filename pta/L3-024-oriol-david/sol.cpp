#include <bits/stdc++.h>
using namespace std;

struct Pt { double x, y; };
static inline double dis(const Pt& a, const Pt& b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return sqrt(dx*dx + dy*dy);
}

// 一条路线的总长度（从 st 出发依次访问 r）
static double routeLen(const Pt& st, const vector<int>& r, const vector<Pt>& p) {
    double s = 0; Pt cur = st;
    for (int x : r) { s += dis(cur, p[x]); cur = p[x]; }
    return s;
}

// 单条路线内的 2-opt
static void twoOpt(const Pt& st, vector<int>& r, const vector<Pt>& p) {
    bool improved = true;
    while (improved) {
        improved = false;
        int k = (int)r.size();
        for (int i = 0; i < k && !improved; ++i) {
            for (int j = i + 1; j < k; ++j) {
                Pt prev = (i == 0 ? st : p[r[i-1]]);
                double olde = dis(prev, p[r[i]]);
                double newe = dis(prev, p[r[j]]);
                if (j + 1 < k) {
                    olde += dis(p[r[j]], p[r[j+1]]);
                    newe += dis(p[r[i]], p[r[j+1]]);
                }
                if (newe + 1e-9 < olde) {
                    reverse(r.begin() + i, r.begin() + j + 1);
                    improved = true;
                    break;
                }
            }
        }
    }
}

static double insCost(const Pt& st, const vector<int>& r, int pos, int x, const vector<Pt>& p) {
    Pt prev = (pos == 0 ? st : p[r[pos-1]]);
    if (pos == (int)r.size()) return dis(prev, p[x]);
    Pt nxt = p[r[pos]];
    return dis(prev, p[x]) + dis(p[x], nxt) - dis(prev, nxt);
}

static double lenAfterRemove(const vector<int>& r, const Pt& st, int idx,
                             const vector<Pt>& p, double curLen) {
    int k = (int)r.size();
    Pt prev = (idx == 0 ? st : p[r[idx-1]]);
    Pt cur = p[r[idx]];
    double olde = dis(prev, cur);
    double newe = 0;
    if (idx + 1 < k) {
        Pt nxt = p[r[idx+1]];
        olde += dis(cur, nxt);
        newe += dis(prev, nxt);
    }
    return curLen - olde + newe;
}

static double lenAfterInsert(const vector<int>& r, const Pt& st, int pos, int x,
                             const vector<Pt>& p, double curLen) {
    Pt prev = (pos == 0 ? st : p[r[pos-1]]);
    if (pos == (int)r.size()) return curLen + dis(prev, p[x]);
    Pt nxt = p[r[pos]];
    return curLen - dis(prev, nxt) + dis(prev, p[x]) + dis(p[x], nxt);
}

static double lenAfterReplace(const vector<int>& r, const Pt& st, int pos, int x,
                              const vector<Pt>& p, double curLen) {
    Pt prev = (pos == 0 ? st : p[r[pos-1]]);
    Pt oldp = p[r[pos]];
    double olde = dis(prev, oldp);
    double newe = dis(prev, p[x]);
    if (pos + 1 < (int)r.size()) {
        Pt nxt = p[r[pos+1]];
        olde += dis(oldp, nxt);
        newe += dis(p[x], nxt);
    }
    return curLen - olde + newe;
}

struct Sol {
    vector<int> o, d;          // 两人各自访问的点序列
    double lo = 0, ld = 0;     // 两人路线长度
    double mk() const { return max(lo, ld); }
};

// 更优判定：先比 makespan，再比总长
static bool better(double m, double s, double bm, double bs) {
    if (m + 1e-9 < bm) return true;
    if (fabs(m - bm) <= 1e-9 && s + 1e-9 < bs) return true;
    return false;
}

// 随机顺序 + 交错贪心插入得到初始解
static Sol buildInit(const vector<Pt>& p, const Pt& so, const Pt& sd, mt19937& rng) {
    vector<int> ord(20);
    iota(ord.begin(), ord.end(), 0);
    shuffle(ord.begin(), ord.end(), rng);

    Sol a;
    for (int x : ord) {
        double bm = 1e100, bs = 1e100;
        int who = -1, pos = -1;

        for (int q = 0; q <= (int)a.o.size(); ++q) {
            double nlo = a.lo + insCost(so, a.o, q, x, p);
            double nm = max(nlo, a.ld), ns = nlo + a.ld;
            if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; who = 0; pos = q; }
        }
        for (int q = 0; q <= (int)a.d.size(); ++q) {
            double nld = a.ld + insCost(sd, a.d, q, x, p);
            double nm = max(a.lo, nld), ns = a.lo + nld;
            if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; who = 1; pos = q; }
        }

        if (who == 0) a.o.insert(a.o.begin() + pos, x);
        else a.d.insert(a.d.begin() + pos, x);
        a.lo = routeLen(so, a.o, p);
        a.ld = routeLen(sd, a.d, p);
    }
    return a;
}

// 局部搜索：2-opt + 跨路线单点搬移 + 跨路线交换 + 2-opt* 后缀交换
static void localSearch(Sol& a, const vector<Pt>& p, const Pt& so, const Pt& sd) {
    twoOpt(so, a.o, p);
    twoOpt(sd, a.d, p);
    a.lo = routeLen(so, a.o, p);
    a.ld = routeLen(sd, a.d, p);

    int it = 0;
    while (it++ < 400) {
        double bm = a.mk(), bs = a.lo + a.ld;
        int typ = -1, ai = -1, ap = -1, bj = -1;

        // O -> D 单点搬移
        for (int i = 0; i < (int)a.o.size(); ++i) {
            double nlo = lenAfterRemove(a.o, so, i, p, a.lo);
            for (int q = 0; q <= (int)a.d.size(); ++q) {
                double nld = lenAfterInsert(a.d, sd, q, a.o[i], p, a.ld);
                double nm = max(nlo, nld), ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 0; ai = i; ap = q; }
            }
        }
        // D -> O 单点搬移
        for (int j = 0; j < (int)a.d.size(); ++j) {
            double nld = lenAfterRemove(a.d, sd, j, p, a.ld);
            for (int q = 0; q <= (int)a.o.size(); ++q) {
                double nlo = lenAfterInsert(a.o, so, q, a.d[j], p, a.lo);
                double nm = max(nlo, nld), ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 1; ai = j; ap = q; }
            }
        }
        // 跨路线单点交换
        for (int i = 0; i < (int)a.o.size(); ++i) {
            for (int j = 0; j < (int)a.d.size(); ++j) {
                double nlo = lenAfterReplace(a.o, so, i, a.d[j], p, a.lo);
                double nld = lenAfterReplace(a.d, sd, j, a.o[i], p, a.ld);
                double nm = max(nlo, nld), ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 2; ai = i; bj = j; }
            }
        }

        // 2-opt*：交换两条路线的后缀，用前缀/后缀和 O(1) 计算新长度
        int ko = (int)a.o.size(), kd = (int)a.d.size();
        vector<double> preO(ko+1, 0), sufO(ko+1, 0), preD(kd+1, 0), sufD(kd+1, 0);
        for (int i = 0; i < ko; ++i) {
            Pt prev = (i == 0 ? so : p[a.o[i-1]]);
            preO[i+1] = preO[i] + dis(prev, p[a.o[i]]);
        }
        for (int i = ko - 1; i >= 0; --i)
            sufO[i] = sufO[i+1] + (i + 1 < ko ? dis(p[a.o[i]], p[a.o[i+1]]) : 0.0);
        for (int j = 0; j < kd; ++j) {
            Pt prev = (j == 0 ? sd : p[a.d[j-1]]);
            preD[j+1] = preD[j] + dis(prev, p[a.d[j]]);
        }
        for (int j = kd - 1; j >= 0; --j)
            sufD[j] = sufD[j+1] + (j + 1 < kd ? dis(p[a.d[j]], p[a.d[j+1]]) : 0.0);

        for (int i = 0; i <= ko; ++i) {
            for (int j = 0; j <= kd; ++j) {
                if ((i == ko && j == kd) || (i == 0 && j == 0)) continue;
                double nlo, nld;
                if (j == kd) nlo = preO[i];
                else {
                    Pt last = (i == 0 ? so : p[a.o[i-1]]);
                    nlo = preO[i] + dis(last, p[a.d[j]]) + sufD[j];
                }
                if (i == ko) nld = preD[j];
                else {
                    Pt last = (j == 0 ? sd : p[a.d[j-1]]);
                    nld = preD[j] + dis(last, p[a.o[i]]) + sufO[i];
                }
                double nm = max(nlo, nld), ns = nlo + nld;
                if (better(nm, ns, bm, bs)) { bm = nm; bs = ns; typ = 3; ai = i; bj = j; }
            }
        }

        if (typ == -1) break;

        if (typ == 0) {
            int x = a.o[ai];
            a.o.erase(a.o.begin() + ai);
            a.d.insert(a.d.begin() + ap, x);
        } else if (typ == 1) {
            int x = a.d[ai];
            a.d.erase(a.d.begin() + ai);
            a.o.insert(a.o.begin() + ap, x);
        } else if (typ == 2) {
            swap(a.o[ai], a.d[bj]);
        } else {
            vector<int> no(a.o.begin(), a.o.begin() + ai);
            no.insert(no.end(), a.d.begin() + bj, a.d.end());
            vector<int> nd(a.d.begin(), a.d.begin() + bj);
            nd.insert(nd.end(), a.o.begin() + ai, a.o.end());
            a.o.swap(no);
            a.d.swap(nd);
        }

        twoOpt(so, a.o, p);
        twoOpt(sd, a.d, p);
        a.lo = routeLen(so, a.o, p);
        a.ld = routeLen(sd, a.d, p);
    }
}

// ILS 扰动：反转子段 / 跨路线搬一点 / 跨路线交换一点
static void perturb(Sol& a, mt19937& rng) {
    int mode = rng() % 3;
    if (mode == 0) {
        vector<int>& r = (rng() & 1) ? a.o : a.d;
        int k = (int)r.size();
        if (k >= 4) {
            int i = rng() % k, j = rng() % k;
            if (i > j) swap(i, j);
            if (i < j) reverse(r.begin() + i, r.begin() + j + 1);
        }
    } else if (mode == 1) {
        if (a.o.size() > 1) {
            int i = rng() % a.o.size();
            int x = a.o[i];
            a.o.erase(a.o.begin() + i);
            int q = rng() % (a.d.size() + 1);
            a.d.insert(a.d.begin() + q, x);
        }
    } else {
        if (!a.o.empty() && !a.d.empty())
            swap(a.o[rng() % a.o.size()], a.d[rng() % a.d.size()]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    mt19937 rng(1234567);              // 固定种子，输出稳定

    cout.setf(ios::fixed);
    cout << setprecision(0);

    while (T--) {
        vector<vector<Pt>> groups(20, vector<Pt>(20));
        for (int g = 0; g < 20; ++g)
            for (int i = 0; i < 20; ++i)
                cin >> groups[g][i].x >> groups[g][i].y;

        Pt so{7, 7}, sd{8, 8};
        vector<Sol> ans(20);

        for (int g = 0; g < 20; ++g) {
            Sol best;
            best.lo = best.ld = 1e100;
            // 多组随机重启（配合强局部搜索，少量重启即可达到最优）
            for (int r = 0; r < 32; ++r) {
                Sol cur = buildInit(groups[g], so, sd, rng);
                localSearch(cur, groups[g], so, sd);
                if (better(cur.mk(), cur.lo + cur.ld, best.mk(), best.lo + best.ld))
                    best = cur;
            }
            // 迭代局部搜索：从当前最优出发扰动再搜索（少量次数用于跳出局部最优）
            for (int t = 0; t < 32; ++t) {
                Sol cand = best;
                perturb(cand, rng);
                localSearch(cand, groups[g], so, sd);
                if (better(cand.mk(), cand.lo + cand.ld, best.mk(), best.lo + best.ld))
                    best = cand;
            }
            ans[g] = best;

            // 下一组从本组两人的终点出发
            if (!best.o.empty()) so = groups[g][best.o.back()];
            if (!best.d.empty()) sd = groups[g][best.d.back()];
        }

        cout << 20 << '\n';
        for (int g = 0; g < 20; ++g) {
            cout << ans[g].o.size() << ' ' << ans[g].d.size() << '\n';
            for (int i = 0; i < (int)ans[g].o.size(); ++i) {
                if (i) cout << ' ';
                cout << ans[g].o[i];
            }
            cout << '\n';
            for (int i = 0; i < (int)ans[g].d.size(); ++i) {
                if (i) cout << ' ';
                cout << ans[g].d[i];
            }
            cout << '\n';
        }
    }
    return 0;
}
