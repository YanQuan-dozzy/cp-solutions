# 1033 Strings of Red and Blue · 红蓝珠子串

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1033 Strings of Red and Blue（35 分） |
| 考点 | 组合计数、子集和 DP、三角数判定 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(k·N)，k = O(√N)，N ≤ 2×10⁵ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1621700638587564032>（1033 Strings of Red and Blue）
> 时限 600 ms / 内存 65536 KB；本题 35 分，作者 杨洋
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Eva has two strings of beads, one with $$A$$ red beads and the other with $$B$$ blue ones.  She would like to make a string of red and blue beads in the following way:

- Eva would take beads from the two strings step by step.
- At the $$i$$-th step, she can take away exactly $$i$$ beads from one of the strings, and chain them into the resulting string.
- Eva is supposed to obtain a string of exactly $$N$$ beads.

How many different results can Eva obtain?

Two results are cosidered to be different if there is at least one step that Eva chooses to take beads from different strings.

### 输入格式

Each input file contains one test case which gives in a line three integers: $$N$$ ($$0<N\le 2\times 10^5$$), $$A$$ and $$B$$ ($$0\le A, B\le 10^5$$).  The definitions are given in the description of the problem.

### 输出格式

For each test case, print in a line the number of different ways to obtain a string of exactly $$N$$ beads.  Since the answer might be too large, output the result modulo 1000000007 (that is, $$10^9 + 7$$).

### 提示

The four different results are shown by the following figure.

![beads.JPG](~/9214ac98-0047-4593-b072-a2dcc880ec9b.JPG)

### 样例

输入：
```text
10 4 7
```

输出：
```text
4
```

## 题意

A 颗红珠、B 颗蓝珠。第 i 步必须从某一串里恰好取 i 颗接到结果串后面，直到结果串恰好 N 颗。问有多少种不同的取法（按每步选红/蓝区分），对 10⁹+7 取模。

## 思路

第 i 步取 i 颗，所以取 k 步后总数必然是 `k(k+1)/2`。先判断 N 是否能写成三角数：不能就输出 0；能就确定 k。

问题变成：把 `{1,2,…,k}` 分成两组，红组之和 ≤ A、蓝组之和 ≤ B（两组和相加恰为 N）。等价于红组之和 s 满足 `N−B ≤ s ≤ A`。用 0/1 背包（每个数只能用一次）统计凑出各和的方案数，再把合法区间的 dp 值加起来。

## 实现要点

* N 不是三角数时无解，直接输出 0；
* 背包容量只需到 N，k ≤ 632；
* 区间下界 `N−B` 可能为负，要 clamp 到 0；
* 答案取模。

## 验证

官方样例 `10 4 7` → 4（红组和为 3 或 4 的 4 种分法）。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.080 s / 2.1 MB，提交号 `2127594006689550336`。
