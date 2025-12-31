# 1030 Beautiful Subsequence · 美丽子序列计数

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1030 Beautiful Subsequence（35 分） |
| 考点 | 补集计数、树状数组、按值域 DP |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(n log V)，n ≤ 10⁵、V ≤ 10⁵ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1478636499909017600>（1030 Beautiful Subsequence）
> 时限 1000 ms / 内存 65536 KB；本题 35 分，作者 曹鹏
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given an integer $$m$$, we consider a sequence (with at least 2 elements) as **beautiful** if it contains 2 neighbors with difference no larger than $$m$$. Given an integer sequence with $$n$$ elements, your job is to calculate the number of beautiful subsequences in it.

### 输入格式

Each input file contains one test case.  For each case, the first line contains 2 positive integers $$n$$ and $$m$$ ($$2 \le n \le 10^5$$, $$1 \le m \le 10^3$$). Then $$n$$ positive integers follow in the next line, each no larger than $$10^5$$, indicating the sequence.  All the numbers in a line are separated by a space.

### 输出格式

Output the number of beautiful subsequences of the original sequence. Since the answer might be too large, output the result modulo 1000000007 ($$10^9 + 7$$).

### 提示

The beautiful subsequences of the sample input are:

```
(1) Indices {1, 2}, values {5, 3}
(2) Indices {1, 4}, values {5, 6}
(3) Indices {3, 4}, values {8, 6}
(4) Indices {1, 2, 3}, values {5, 3, 8}
(5) Indices {1, 2, 4}, values {5, 3, 6}
(6) Indices {1, 3, 4}, values {5, 8, 6}
(7) Indices {2, 3, 4}, values {3, 8, 6}
(8) Indices {1, 2, 3, 4}, values {5, 3, 8, 6}
```

### 样例

输入：
```text
4 2
5 3 8 6
```

输出：
```text
8
```

## 题意

称一个长度 ≥ 2 的子序列是「美丽」的，如果存在**相邻两项之差 ≤ m**。给定序列，求美丽子序列的个数（对 10⁹+7 取模）。

## 思路

正着数不好数，数补集：所有非空子序列 − 「任意相邻两项之差都 > m」的子序列（坏子序列）。

坏子序列用 DP 数：`dp[x]` = 以值 x 结尾的坏子序列个数。处理到元素 x 时，新产生的坏子序列 = 单独一个 x + 接在所有「结尾值 ≤ x−m−1 或 ≥ x+m+1」的坏子序列后面。用树状数组维护 `dp` 的按值域前缀和，两个区间查询即可。

答案 = `(2ⁿ − 1) − Σ dp[x]`。

## 实现要点

* 空子序列不算，最后要扣掉；单元素子序列在补集里要保留，做差时自动抵消；
* 差值用 `|a−b| > m`，所以要查 `[1, x−m−1]` 和 `[x+m+1, V]` 两段；
* 2ⁿ 用快速幂，别用移位；
* 值域只有 10⁵，树状数组比 map 快很多。

## 验证

官方样例 `4 2 / 5 3 8 6` → 8（暴力枚举 2⁴−1 个子序列一致）。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.023 s / 1.7 MB，提交号 `2127593798087458816`。
