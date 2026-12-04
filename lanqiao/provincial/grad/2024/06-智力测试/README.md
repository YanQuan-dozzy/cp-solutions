# F · 智力测试

> 2024 省赛 研究生组 · 编程 · ★★★★ · 计数 / 组合数
> 洛谷：暂无收录
> 验证：官方样例 1/1 通过，对拍通过

## 题面

> 官方题面取自蓝桥云课 [《第十五届蓝桥杯大赛软件赛省赛C/C++ 研究生组》第 6 题（F 题）](https://www.lanqiao.cn/paper/4398/problem/19720/)，原文照录。

#### 问题描述

小蓝考上了世界上最好的魔法师学校，然而入学第一件事就是智力测试，老师给出了一个 $n \times m$ 大小的棋盘，同时对每行每列设置了权重 $\lbrace R_{1},R_{2},\cdots ,R_{n}\rbrace$ 和 $\lbrace C_{1},C_{2},\cdots ,C_{m} \rbrace$，因此，对于第 $r$ 行第 $c$ 列的格子 $(r, c)$，其权重为一个二元组 $(R_{r},C_{c})$ 。

小蓝可以在格子之间进行移动，若某时刻小蓝在格子 $( r, c)$，那么他可以一步走到任意的格子 $ (r^{\prime }, c)$ 或 $(r,{c}^{\prime })$，其中 ${r}^{\prime },{c}^{\prime }$ 满足:

1. $R_{{r}^{\prime }} > R_{r},C_{{c}^{\prime }} > C_{c}$。

2. `$\nexists {r}^{\prime \prime } \cdot {R}_{{r}^{\prime }} > {R}_{{r}^{\prime \prime }} > {R}_{r};\nexists {c}^{\prime \prime } \cdot {C}_{{c}^{\prime }} > {C}_{{c}^{\prime \prime }} > {C}_{c}$` 。

之后，老师提出了 $T$ 个问题，第 $i$ 个问题为：假设小蓝从格子 `$\left( {{s}_{r}^{i},{s}_{c}^{i}}\right)$` 出发，移动到格子 `$\left( {{t}_{r}^{i},{t}_{c}^{i}}\right)$` 有多少种不同的走法，答案对 $\text{1000000007}$ 取模。

#### 输入格式

输入的第一行包含三个正整数 $n, m, T$，相邻整数之间使用一个空格分隔。

第二行包含 $n$ 个正整数 $R_{1},R_{2},\cdots ,R_{n}$，相邻整数之间使用一个空格分隔。

第三行包含 $m$ 个正整数 $C_{1},C_{2},\cdots ,C_{m}$，相邻整数之间使用一个空格分隔。

接下来 $T$ 行,第 $i$ 行包含四个正整数 $s_{r}^{i},s_{c}^{i},t_{r}^{i},t_{c}^{i}$，相邻整数之间使用一个空格分隔。

#### 输出格式

输出 $T$ 行，每行包含一个整数，依次表示每个问题的答案。

#### 样例输入

```text
4 4 2
4 2 3 1
2 1 2 1
4 4 1 1 
2 2 2 4
```

#### 样例输出

```text
4
0
```

#### 样例说明

询问 $1$：

$\left( {4,4}\right) \rightarrow \left( {2,4}\right) \rightarrow \left( {3,4}\right) \rightarrow \left( {1,4}\right) \rightarrow \left( {1,1}\right)$

$\left( {4,4}\right) \rightarrow \left( {2,4}\right) \rightarrow \left( {3,4}\right) \rightarrow \left( {3,1}\right) \rightarrow \left( {1,1}\right)$

$\left( {4,4}\right) \rightarrow \left( {2,4}\right) \rightarrow \left( {2,1}\right) \rightarrow \left( {3,1}\right) \rightarrow \left( {1,1}\right)$

$\left( {4,4}\right) \rightarrow \left( {4,1}\right) \rightarrow \left( {2,1}\right) \rightarrow \left( {3,1}\right) \rightarrow \left( {1,1}\right)$ 。

询问 $2$：

不存在方案可以从 $\left( {2,2}\right)$ 走到 $\left( {2,4}\right)$。

#### 评测用例规模与约定

对于 ${20}\\%$ 的评测用例，$1 \leq n, m, T \leq {10}^{3}$；

对于所有评测用例，`$1 \leq n, m, T \leq {10}^{5},1 \leq {R}_{i},{C}_{i} \leq {10}^{8},1 \leq {s}_{r}^{i},{t}_{r}^{i} \leq n$`，`$1 \leq {s}_{c}^{i},{t}_{c}^{i} \leq m$`。

## 思路

把 R、C 各自按「不同值」分层（层号 = 比它小的不同值个数）。行只能一层一层往上跳，
列同理，且行列跳可以任意交错。从 (sr,sc) 到 (tr,tc) 要求：

- 行层数差 u = lvR[tr] - lvR[sr] ≥ 0、列层数差 v ≥ 0；
- 若 u = 0，则必须 sr = tr（层数不增就没法换行）；列同理。

走法数：

    走法 = C(u+v, u) × Π(中间各行层的行数) × Π(中间各列层的列数)

- `C(u+v, u)` 是行列跳的交错方式数；
- 中间层（不含最后一层）可以落在该层任意一行/列，所以乘上该层的个数；
- 最后一跳必须落在目标行/列，没有选择。

## 实现要点

- 层号用排序 + `lower_bound` 压缩；每层的行数/列数统计出来做**前缀乘积**。
- 区间乘积 = `pre[hi] / pre[lo+1]`，除法用模逆元（`pow(x, MOD-2)`）。
- 组合数用阶乘 + 逆阶乘，上界 n+m。
- T ≤ 10^5，每次查询 O(log MOD)。

## 坑点

- **u = 0 但 sr ≠ tr 时答案为 0**（层数不变就无法换行），样例第二问就是这种情况。
- 前缀乘积的区间要先想清楚：`pre[k]` 是 0..k-1 层的乘积，区间是 (lv[sr], lv[tr]) 开区间。
- 行列两边的层数、前缀乘积都要分别维护，别混用。
- 乘逆元前确认前缀乘积非 0（每层个数 ≤ 10^5 < MOD，安全）。

## 验证

```bash
g++ -std=c++17 -O2 -o sol sol.cpp
./sol < samples/official1.in
# 4
# 0
```

官方样例两问 4、0。另与「记忆化搜所有跳法」的暴力对拍 20 组（n, m ≤ 4），0 失败；
n = m = T = 10^5 极限数据实测 0.30 s。

## OJ 实测

- 蓝桥云课 OJ：**100% 通过**
- 实测对象：题号 `19720` 的 C++ 实现（`sol.cpp`）；结论按题记，同一题在其他组别目录的副本不重复提交。

## 多语言实测

- 本目录语言（C++）：100% 通过（同题 C++ 实测结论，见「OJ 实测」）
- 同题 Java：**100% 通过**（2026-12-04 实测，`pass_rate=100`，67 ms / 42800 KB）
- 同题 Python3：**100% 通过**（2026-12-04 实测，`pass_rate=100`，16 ms / 9568 KB）
- 同一道题在不同语言场次各存一份本语言实现，语言间结论独立实测；未满分的语言以本段为准。
## 文件

- `sol.cpp`
- `samples/official1.in` / `.out`
