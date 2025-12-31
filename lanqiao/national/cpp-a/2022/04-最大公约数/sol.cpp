// 蓝桥杯 2022 国赛 C/C++ A 组 · D · 最大公约数
// 题意：n 次询问，统计矩形 a≤x≤b, c≤y≤d 中满足 gcd(x,y)=k 的数对个数。
// 做法：令 x=k·x', y=k·y'，转化为统计 gcd(x',y')=1；
//       用莫比乌斯反演：F(x,y)=Σ_{d≤min(x,y)} μ(d)·⌊x/d⌋⌊y/d⌋，整除分块 O(√N) 一次。
//       矩形答案用二维容斥：F(b,d)-F(a-1,d)-F(b,c-1)+F(a-1,c-1)。
// 复杂度：预处理 O(N)，每次询问 O(√N)，N=50000。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 50000;
int mu[MAXN + 5];
long long preMu[MAXN + 5];
bool notPrime[MAXN + 5];
vector<int> primes;

// 线性筛求莫比乌斯函数
void sieve() {
    mu[1] = 1;
    for (int i = 2; i <= MAXN; ++i) {
        if (!notPrime[i]) {
            primes.push_back(i);
            mu[i] = -1;
        }
        for (int p : primes) {
            if (1LL * i * p > MAXN) break;
            notPrime[i * p] = true;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            } else {
                mu[i * p] = -mu[i];
            }
        }
    }
    for (int i = 1; i <= MAXN; ++i) preMu[i] = preMu[i - 1] + mu[i];
}

// 1..x 与 1..y 中 gcd=1 的数对个数
long long countCoprime(int x, int y) {
    if (x <= 0 || y <= 0) return 0;
    long long res = 0;
    for (int l = 1, r; l <= min(x, y); l = r + 1) {
        r = min(x / (x / l), y / (y / l));
        res += (preMu[r] - preMu[l - 1]) * 1LL * (x / l) * (y / l);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();

    int n;
    cin >> n;
    while (n--) {
        int a, b, c, d, k;
        cin >> a >> b >> c >> d >> k;
        // 缩放为 gcd=1 的坐标系
        int x1 = (a + k - 1) / k, x2 = b / k;
        int y1 = (c + k - 1) / k, y2 = d / k;
        long long ans = countCoprime(x2, y2)
                      - countCoprime(x1 - 1, y2)
                      - countCoprime(x2, y1 - 1)
                      + countCoprime(x1 - 1, y1 - 1);
        cout << ans << '\n';
    }
    return 0;
}
