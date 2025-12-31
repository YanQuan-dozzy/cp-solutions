# 1029 Array Cutting Score · 切分数组的分数之积

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1029 Array Cutting Score（35 分） |
| 考点 | 组合计数、Vandermonde 卷积、快速幂 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(n² log MOD)，n ≤ 1000 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1478636403210989568>（1029 Array Cutting Score）
> 时限 400 ms / 内存 65536 KB；本题 35 分，作者 曹鹏
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given an integer array of length $$n$$, cut the array into $$m$$ ($$\le n$$) subarrays by exactly $$(m-1)$$ cuts.  **Array cutting score** is defined to be the product of all the sums of the subarray elements.  Your job is to calculate the product of the scores of all the possible ways of array-cutting.

### 输入格式

Each input file contains one test case. For each case, the first line contains two positive integers $$n$$ and $$m$$ ($$1\le m \le n \le 10^3$$).  The second line contains $$n$$ positive integers no larger than $$10^9$$ separated by a single space..

### 输出格式

Output the product of the scores of all the possible ways of array-cutting in a single line. Since the answer might be too large, output the result modulo 1000000007 ($$10^9 + 7$$).

### 样例

输入：
```text
5 2
5 1 2 3 4
```

输出：
```text
6652800
```

## 题意

把长度 n 的数组切成 m 段（m−1 刀），每种切法的「分数」是各段和的乘积。求**所有切法**分数的乘积，对 10⁹+7 取模。

## 思路

换个视角：答案等于「所有切法里出现过的每个段 [i..j] 的和」的幂次乘积，幂次就是该段在所有切法里出现的次数。设段 [i..j] 出现次数为 e(i,j)，则由组合计数（把左、右两侧分别切成若干非空段，总段数 m−1）可得

* `i = 0, j = n−1`：`e = [m == 1]`；
* `i = 0`：`e = C(n−2−j, m−2)`；
* `j = n−1`：`e = C(i−1, m−2)`；
* 其它：`e = C(i + n − j − 3, m−3)`（可看成 Vandermonde 卷积的结果）。

答案 = `Π S(i,j)^{e(i,j)} mod 1e9+7`。指数要对 `MOD−1` 取模（费马小定理），组合数用 Pascal 表在模 `MOD−1` 下预处理。

## 实现要点

* 指数模的是 `MOD−1`，不是 `MOD`；
* 若某个段和是 `MOD` 的倍数且指数为正，答案直接是 0；
* e = 0 的段直接跳过，能省掉大部分快速幂；
* m = 1 时只有一整段，答案就是数组和。

## 验证

官方样例 `5 2 / 5 1 2 3 4` → 6652800（与暴力枚举所有切法求积一致）。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.052 s / 4.5 MB，提交号 `2127593768067207168`。
