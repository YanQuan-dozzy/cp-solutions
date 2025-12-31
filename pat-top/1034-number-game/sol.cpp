#include <bits/stdc++.h>
using namespace std;

// 三种操作：+1、-1、×N（N>1），边权都是 1，直接 BFS。
// 值域取 [-3e5, 3e5]：最优解不会跑得比目标远太多（乘 N 只会放大绝对值）。
int main() {
    int K;
    if (scanf("%d", &K) != 1) return 0;
    const int LO = -300000, HI = 300000, SZ = HI - LO + 1;
    vector<int> dist(SZ, -1);
    vector<int> q(SZ);
    while (K--) {
        int A, B, N;
        scanf("%d %d %d", &A, &B, &N);
        fill(dist.begin(), dist.end(), -1);
        int head = 0, tail = 0;
        int s = A - LO;
        dist[s] = 0;
        q[tail++] = s;
        while (head < tail) {
            int cur = q[head++];
            if (cur + LO == B) break;
            int vals[3] = {cur + 1, cur - 1, 0};
            long long mul = (long long)(cur + LO) * N;
            bool hasMul = (mul >= LO && mul <= HI);
            int cnt = hasMul ? 3 : 2;
            if (hasMul) vals[2] = (int)(mul - LO);
            for (int i = 0; i < cnt; ++i) {
                int nx = vals[i];
                if (nx < 0 || nx >= SZ || dist[nx] != -1) continue;
                dist[nx] = dist[cur] + 1;
                q[tail++] = nx;
            }
        }
        printf("%d\n", dist[B - LO]);
    }
    return 0;
}
