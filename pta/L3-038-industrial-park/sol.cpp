#include <bits/stdc++.h>
using namespace std;

static inline long long absDist(long long x, long long p) {
    return x >= p ? x - p : p - x;
}

// 求每个位置 p 到最近 t 个有序点 a 的距离和
// 时间复杂度 O(N + |a|)
vector<long long> nearestSum(const vector<int>& a, int t, int N) {
    vector<long long> res(N + 1, 0);
    if (t <= 0) return res;

    const int L = (int)a.size();
    vector<long long> pref(L + 1, 0);
    for (int i = 0; i < L; ++i) {
        pref[i + 1] = pref[i] + a[i];
    }

    int l = 0;      // 当前最优窗口 [l, l + t)
    int split = 0;  // 第一个满足 a[split] > p 的下标

    for (int p = 1; p <= N; ++p) {
        while (split < L && a[split] <= p) ++split;

        // p 增大，最优窗口左端点只会右移
        while (l + t < L &&
               absDist(a[l + t], p) < absDist(a[l], p)) {
            ++l;
        }

        int r = l + t;
        int mid = split;
        if (mid < l) mid = l;
        else if (mid > r) mid = r;

        long long leftCnt = mid - l;
        long long rightCnt = r - mid;

        res[p] =
            (long long)p * leftCnt - (pref[mid] - pref[l])
          + (pref[r] - pref[mid]) - (long long)p * rightCnt;
    }

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, M, k;
        cin >> N >> M >> k;

        string S;
        cin >> S;

        vector<int> one, zero;
        vector<int> zeroPref(N + 1, 0);

        for (int i = 1; i <= N; ++i) {
            if (S[i - 1] == '1') one.push_back(i);
            else zero.push_back(i);

            zeroPref[i] = zeroPref[i - 1] + (S[i - 1] == '0');
        }

        const int maxL = N - k + 1;
        const int half = k / 2;

        vector<long long> winSum(N + 1);
        vector<unsigned char> needQuota(N + 1, 0);
        bool anyQuota = false;

        // 先求“离 p 最近的 k 块地”的答案
        for (int p = 1; p <= N; ++p) {
            int base = p - half;
            if (base < 1) base = 1;
            else if (base > maxL) base = maxL;

            long long best = LLONG_MAX;
            int bestZeros = N + 1;

            int l0 = (base > 1 ? base - 1 : base);
            int l1 = (base < maxL ? base + 1 : base);

            for (int l = l0; l <= l1; ++l) {
                int r = l + k - 1;
                if (p < l || p > r) continue;

                long long dl = p - l;
                long long dr = r - p;

                long long sum =
                    dl * (dl + 1) / 2 +
                    dr * (dr + 1) / 2;

                int zeros = zeroPref[r] - zeroPref[l - 1];

                if (sum < best ||
                    (sum == best && zeros < bestZeros)) {
                    best = sum;
                    bestZeros = zeros;
                }
            }

            winSum[p] = best;

            if (bestZeros > M) {
                needQuota[p] = 1;
                anyQuota = true;
            }
        }

        // 所有位置都不需要动用新建名额
        if (!anyQuota) {
            for (int p = 1; p <= N; ++p) {
                cout << winSum[p] << (p == N ? '\n' : ' ');
            }
            continue;
        }

        const int needOne = k - M;

        vector<long long> useZero(N + 1, 0);
        vector<long long> useOne(N + 1, 0);

        if (M > 0 && M <= (int)zero.size()) {
            useZero = nearestSum(zero, M, N);
        }
        if (needOne > 0 && needOne <= (int)one.size()) {
            useOne = nearestSum(one, needOne, N);
        }

        for (int p = 1; p <= N; ++p) {
            long long ans = needQuota[p]
                          ? useZero[p] + useOne[p]
                          : winSum[p];

            cout << ans << (p == N ? '\n' : ' ');
        }
    }

    return 0;
}
