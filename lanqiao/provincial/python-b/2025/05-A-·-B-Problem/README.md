# E · A · B Problem

> 2025 省赛 Python B 组 · 编程 · ★★★ · 约数计数 / 前缀和
> 洛谷 [P12174](https://www.luogu.com.cn/problem/P12174)
> 验证：官方样例 2/2 通过，随机对拍通过

## 题面

> 官方题面取自洛谷 [P12174](https://www.luogu.com.cn/problem/P12174)，原文照录。

设有两个二维向量 $\overrightarrow{A}(X_A, Y_A), \overrightarrow{B}(X_B, Y_B)$。给定 $L$，求 $(X_A, Y_A), (X_B, Y_B)$ 有多少种不同的取值，使得：

1. $X_A, Y_A, X_B, Y_B$ 均为正整数；
2. $\overrightarrow{A} \cdot \overrightarrow{B} \leq L$，其中 $\overrightarrow{A} \cdot \overrightarrow{B}$ 表示 $\overrightarrow{A}, \overrightarrow{B}$ 的内积，即 $X_A \cdot X_B + Y_A \cdot Y_B$。

## 思路

令 $s=X_A X_B$、$t=Y_A Y_B$，则内积条件就是 $s+t\le L$，而 $X_AX_B=s$ 的正整数解个数是 $s$ 的约数个数
$\tau(s)$（$t$ 同理）。于是答案

$$\sum_{s\ge1}\sum_{t\ge1}[s+t\le L]\,\tau(s)\tau(t)=\sum_{s=1}^{L-1}\tau(s)\cdot D(L-s),\qquad D(x)=\sum_{t=1}^{x}\tau(t).$$

用调和级数筛 $O(L\log L)$ 求出所有 $\tau$，再做前缀和 $D$，最后一趟乘起来即可。

## 实现要点

- $\tau$ 的筛法：`for i in 1..L: for j in i, 2i, ...: d[j] += 1`。
- 先求前缀和 `pre`，再 `ans += d[s] * pre[L-s]`（$s$ 从 1 到 $L-1$，保证 $t\ge1$）。
- 答案可达 $10^{14}$ 量级，Python 大整数天然安全。

## 坑点

- 统计的是四元组 $(X_A,Y_A,X_B,Y_B)$ 的**有序**取值，交换 $A,B$ 算不同。
- 四个分量都是正整数，故 $s,t\ge1$；循环里 $s$ 只取到 $L-1$，剩下的留给 $t\ge1$（`pre[0]=0`）。
- $L\le2^{20}$，纯 Python 的筛法在极限数据上约 1.7 s（本机 CPython），已注明常数较大。

## 验证

```bash
python sol.py < samples/official1.in   # 1
python sol.py < samples/official2.in   # 5
```

官方样例 2/2 通过；另对 $L\le25$ 及 $L\in\{40,61,100\}$ 与四重循环暴力对拍全部一致。

## 文件

- `sol.py`
- `samples/official1.in` / `.out`、`samples/official2.in` / `.out`

