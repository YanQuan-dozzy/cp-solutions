// 蓝桥杯 2025 国赛 C/C++ C 组 · B · 拔河（结果填空）
// 题意：40 个弟子功力分成两组，使两组总功力差最小。
// 做法：折半搜索（meet-in-the-middle）。左右各 20 个，枚举子集和；
//       右半排序后二分查找最接近 total/2 - left 的子集和。总和超过 int64，用 __int128。
// 答案：6566。
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<long long> w = {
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

    vector<__int128> L, R;
    for (int mask = 0; mask < (1 << h); ++mask) {
        __int128 s = 0;
        for (int i = 0; i < h; ++i) if (mask >> i & 1) s += w[i];
        L.push_back(s);
    }
    for (int mask = 0; mask < (1 << (n - h)); ++mask) {
        __int128 s = 0;
        for (int i = 0; i < n - h; ++i) if (mask >> i & 1) s += w[h + i];
        R.push_back(s);
    }
    sort(R.begin(), R.end());

    __int128 total = 0;
    for (long long x : w) total += x;

    __int128 best = total;
    for (__int128 l : L) {
        __int128 need = total / 2 - l;
        auto it = lower_bound(R.begin(), R.end(), need);
        for (auto j = it - 1; j <= it + 1; ++j) {
            if (j >= R.begin() && j < R.end()) {
                __int128 diff = total - 2 * (l + *j);
                if (diff < 0) diff = -diff;
                best = min(best, diff);
            }
        }
    }

    cout << (long long)best << "\n";
    return 0;
}
