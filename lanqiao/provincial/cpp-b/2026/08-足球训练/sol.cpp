// 蓝桥杯 2026 省赛 C/C++ B 组 · H · 足球训练
//
// 题意：m 天分给 n 名队员（k_i 天，sum k_i = m），使 prod (a_i + k_i b_i) 最大，输出模 998244353。
// 做法：prod (a_i + k_i b_i) = prod a_i * prod(每一次训练带来的边际比值)，第 k 次训练队员 i 的
//       边际比值 inc_i(k) = (a_i + k b_i) / (a_i + (k-1) b_i)，随 k 严格递减。于是问题等价于
//       从 n 条递减序列中取最大的 m 个边际值（前缀约束下这样取就是最优）。
//       贪心要 m 步（m 可达 1e9），故先用参数搜索定出阈值再小规模修正：
//       inc_i(k) > t <=> k < t - a_i/b_i，取定点有理数 t = P/Q，则
//       cnt_i = max(0, floor((P*b_i - Q*a_i - 1) / (Q*b_i)))；
//       二分出满足 sum cnt_i >= m 的最小 P，此时 cnt 对应「全部 > P/Q 的边际值」这个合法前缀集合，
//       比 m 多出的个数小于窗口内的边际值个数（每个队员在宽度 1/Q 的窗口内至多一个），不超过 n，
//       用小根堆（__int128 交叉相乘精确比较）逐个删掉最小的已选边际值即可。
// 复杂度：O(n log(maxP) + n log n)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

const ll MOD = 998244353;
const ll Q = 1LL << 20;  // 阈值 t = P/Q 的定点分母，窗口宽度 1/Q < 1

int n;
ll m;
vector<ll> A, B;

// 满足 inc_i(k) > P/Q 的 k >= 1 的个数
static inline ll cntFor(ll P, ll a, ll b) {
    lll num = (lll)P * b - (lll)Q * a - 1;
    if (num < 0) return 0;
    lll den = (lll)Q * b;
    return (ll)(num / den);
}

static lll totalFor(ll P) {
    lll s = 0;
    for (int i = 0; i < n; ++i) s += cntFor(P, A[i], B[i]);
    return s;
}

struct Node {
    int i;
    ll k;  // 表示「第 k 天」的边际比值 inc_i(k)，k >= 1
};

// 比较 inc_x 与 inc_y：返回 -1 / 0 / 1
static inline int cmpInc(const Node &x, const Node &y) {
    lll xl = (lll)A[x.i] + (lll)x.k * B[x.i];
    lll xd = (lll)A[x.i] + (lll)(x.k - 1) * B[x.i];
    lll yl = (lll)A[y.i] + (lll)y.k * B[y.i];
    lll yd = (lll)A[y.i] + (lll)(y.k - 1) * B[y.i];
    lll lhs = xl * yd, rhs = yl * xd;
    if (lhs != rhs) return lhs < rhs ? -1 : 1;
    return 0;
}

struct CmpMin {  // 小根堆：边际比值小的先出堆；相等时按下标破平，保证严格弱序
    bool operator()(const Node &x, const Node &y) const {
        int c = cmpInc(x, y);
        if (c != 0) return c > 0;
        return x.i > y.i;
    }
};

int main() {
    if (scanf("%d %lld", &n, &m) != 2) return 0;
    A.resize(n);
    B.resize(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &A[i], &B[i]);

    // 二分最小 P 使总选中天数 >= m（P 增大 -> 阈值增大 -> 计数不增）
    ll lo = Q, hi = (m + 100002) * Q;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (totalFor(mid) >= (lll)m)
            hi = mid;
        else
            lo = mid + 1;
    }
    ll P1 = lo;

    vector<ll> k(n);
    ll sum = 0;
    for (int i = 0; i < n; ++i) {
        k[i] = cntFor(P1, A[i], B[i]);
        sum += k[i];
    }

    // 多选的部分（<= n 个）都是窗口内最小的边际值，用小根堆逐个退回
    priority_queue<Node, vector<Node>, CmpMin> pq;
    for (int i = 0; i < n; ++i)
        if (k[i] >= 1) pq.push({i, k[i]});
    while (sum > m) {
        Node nd = pq.top();
        pq.pop();
        --k[nd.i];
        --sum;
        if (k[nd.i] >= 1) pq.push({nd.i, k[nd.i]});
    }

    ll ans = 1;
    for (int i = 0; i < n; ++i) {
        ll v = ((A[i] % MOD) + (k[i] % MOD) * (B[i] % MOD) % MOD) % MOD;
        ans = ans * v % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
