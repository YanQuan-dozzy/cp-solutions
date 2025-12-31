// 蓝桥杯 2020 省赛第二场 C/C++ A 组 D · 分配口罩
//
// 题意：15 批口罩只能整批分给两家医院之一，求两家口罩总数之差的最小值。
// 做法：设总和 S，问题等价于「用若干批凑出尽量接近 S/2 的和」。批次只有 15 个，折半枚举：
//       前 7 批、后 8 批各自枚举全部子集和（2^7=128 与 2^8=256 个），后半排序后
//       对前半每个和二分出最接近 S/2 的搭配，取 |S-2x| 的最小值。
// 复杂度：O(2^(n/2) log 2^(n/2))，答案 2400。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    const ll mask[] = {9090400, 8499400, 5926800, 8547000, 4958200,  4422600, 5751200, 4175600,
                       6309600, 5865200, 6604400, 4635000, 10663400, 8087200, 4554000};
    const int n = 15;
    ll total = 0;
    for (ll w : mask) total += w;

    const int h = n / 2;  // 前 h 批一组，其余一组
    vector<ll> right;
    for (int msk = 0; msk < (1 << (n - h)); ++msk) {
        ll s = 0;
        for (int i = h; i < n; ++i)
            if (msk >> (i - h) & 1) s += mask[i];
        right.push_back(s);
    }
    sort(right.begin(), right.end());

    ll bestDiff = LLONG_MAX;
    for (int msk = 0; msk < (1 << h); ++msk) {
        ll s = 0;
        for (int i = 0; i < h; ++i)
            if (msk >> i & 1) s += mask[i];
        ll need = total / 2 - s;  // 后半希望凑出之和
        auto it = lower_bound(right.begin(), right.end(), need);
        for (int t = -1; t <= 1; ++t) {
            ll j = (ll)(it - right.begin()) + t;
            if (j >= 0 && j < (ll)right.size()) bestDiff = min(bestDiff, llabs(total - 2 * (s + right[j])));
        }
    }
    cout << bestDiff << '\n';
    return 0;
}
