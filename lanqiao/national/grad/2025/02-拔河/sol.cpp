// 蓝桥杯 2025 国赛 研究生组 · B · 拔河（结果填空）
// 题意：40 名同学力量值给定，分成两组（人数可不同），每人必入一组，
//       求两组力量和之差的最小绝对值。
// 做法：折半搜索（meet-in-the-middle）。把 40 人分成各 20 人，
//       分别枚举子集和；右半子集和排序后，对左半每个子集和二分最接近 total/2 的组合。
// 答案：6566（C++ 与 Python 两套独立折半实现结果一致）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<ll> w = {
        345590635693812LL, 411735179294186LL, 190029355501347LL, 973598561303630LL,
        18202819016954LL,  739089526396984LL, 41064501651340LL,  287075700776565LL,
        458062562307032LL, 723278851371706LL, 997720296178889LL, 470475557480472LL,
        329586527903215LL, 907379737442406LL, 631284976214798LL, 301204036247736LL,
        747294692547790LL, 914091289062262LL, 144070679727924LL, 988094642462741LL,
        413975599277375LL, 835461430976017LL, 344371572186185LL, 646160866308904LL,
        880407857470630LL, 794629069521762LL, 462180977651587LL, 342038139286302LL,
        854772507978666LL, 694223418935656LL, 567502001946067LL, 881035713848915LL,
        840605474892139LL, 324727089144326LL, 226008847101330LL, 65143946718125LL,
        499249957077991LL, 245803813100131LL, 447887480320685LL, 658036302578844LL
    };
    int n = (int)w.size(), h = n / 2;
    ll total = accumulate(w.begin(), w.end(), 0LL);

    vector<ll> right;
    right.reserve(1 << (n - h));
    for (int mask = 0; mask < (1 << (n - h)); ++mask) {
        ll s = 0;
        for (int i = h; i < n; ++i)
            if (mask >> (i - h) & 1) s += w[i];
        right.push_back(s);
    }
    sort(right.begin(), right.end());
    right.erase(unique(right.begin(), right.end()), right.end());

    ll best = LLONG_MAX;
    for (int mask = 0; mask < (1 << h); ++mask) {
        ll left = 0;
        for (int i = 0; i < h; ++i)
            if (mask >> i & 1) left += w[i];
        ll target = total / 2 - left;
        auto it = lower_bound(right.begin(), right.end(), target);
        if (it != right.end()) best = min(best, llabs(2 * (left + *it) - total));
        if (it != right.begin()) { --it; best = min(best, llabs(2 * (left + *it) - total)); }
    }
    cout << best << "\n";
    return 0;
}
