#include <bits/stdc++.h>
using namespace std;

// 数据生成器
//   gen 0            随机小树（用于对拍，n = 2..10）
//   gen 1            随机大树 n = 40
//   gen 2            菊花（n = 40，根接所有点）
//   gen 3            链（n = 40）
//   gen 4 <k>        k 条等长链挂在根上（n = 40）
//   gen 5            二叉堆形态（n = 40）
// c_i 以一定概率取 0，覆盖边界。

mt19937 rng(712367);
int rnd(int l, int r) { return l + (int)(rng() % (unsigned)(r - l + 1)); }

int main(int argc, char** argv) {
    int mode = argc > 1 ? atoi(argv[1]) : 0;
    int n;
    vector<int> par;   // par[i] 对应节点 i+1（i 从 0 起，par[0] 对应节点 2）
    if (mode == 0) {
        n = rnd(2, 10);
    } else {
        n = 40;
    }
    if (mode == 0 || mode == 1) {
        for (int i = 2; i <= n; ++i) par.push_back(rnd(1, i - 1));
    } else if (mode == 2) {
        for (int i = 2; i <= n; ++i) par.push_back(1);
    } else if (mode == 3) {
        for (int i = 2; i <= n; ++i) par.push_back(i - 1);
    } else if (mode == 4) {
        int k = argc > 2 ? atoi(argv[2]) : 4;
        if (k < 1) k = 1;
        int idx = 1, left = n - 1, j = 0;
        vector<int> prev(k, 1);
        while (left > 0) {
            ++idx;
            par.push_back(prev[j]);
            prev[j] = idx;
            --left;
            j = (j + 1) % k;
        }
    } else {
        for (int i = 2; i <= n; ++i) par.push_back(max(1, i / 2));
    }

    printf("%d\n", n);
    for (int i = 0; i < n - 1; ++i) printf("%d%c", par[i], i + 2 == n ? '\n' : ' ');
    for (int i = 1; i <= n; ++i) {
        int x = (rnd(0, 9) == 0) ? 0 : rnd(0, 999999);
        printf("%d%c", x, i == n ? '\n' : ' ');
    }
    return 0;
}
