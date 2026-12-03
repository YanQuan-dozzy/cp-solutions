// 蓝桥杯 2026 国赛 C/C++ A 组 · B · 圆形灯环
// 题意：2026 个灯珠首尾成环，亮度 0~25；① 任意连续三珠亮度和 ≠ 26；
//       ② 相邻对 (2,6) 出现总次数为偶（含首尾相接）；循环移位视为同一种，求本质不同方案数，模 998244353。
// 解法：Burnside 引理按 d=gcd(n,r) 分组；状态为相邻二元组 (a,b)，转移 (a,b)->(b,c) 当 a+b+c≠26。
//       676 维全计数矩阵 M、目标对 (2,6) 记 -1 的带符号矩阵 S；tr(M^d) 为长 d 基环合法总数，
//       F_even=(tr(M^d)+tr(S^d))/2。基环重复 m=n/d 次：m 偶则整环目标对数恒偶取全量，m 奇取偶子集。
// 推导：n=2026=2·1013（1013 质数），gcd 分组 d=1/2/1013/2026，组数 φ(2026)/φ(d)=1012/1012/1/1。
// 本题为结果填空题：离线由上述矩阵快速幂 + Burnside 求得答案，本地 judge1.out=570826755。
// 可复算程序：.tmp_lanqiao/scratch_work/t5_truebrute.cpp（全 26 色 n=3/4/5 暴力对拍 + n=2026 复核）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << 570826755 << '\n';
    return 0;
}
