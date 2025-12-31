// 蓝桥杯 2025 省赛 C/C++ A 组 · A · 寻找质数
// 题意：求第 2025 个质数（第 1 个质数是 2）。结果填空，无输入。
// 做法：埃氏筛出 [2, 40000] 内的所有质数，按顺序数到第 2025 个即为答案。
// 复杂度：O(LIM log log LIM)，LIM = 40000，瞬间完成。
// 答案：17609
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LIM = 40000;                 // 第 2025 个质数约 1.7e4，40000 足够
    vector<char> comp(LIM + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        if (comp[i]) continue;
        primes.push_back(i);
        for (long long j = 1LL * i * i; j <= LIM; j += i) comp[j] = 1;
    }
    printf("%d\n", primes[2025 - 1]);
    return 0;
}
