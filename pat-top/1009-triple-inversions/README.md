# 1009 Triple Inversions · 三元逆序对

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1009 Triple Inversions（35 分） |
| 考点 | 树状数组、前后缀统计 |
| 代码 | `sol.cpp`、`verify.cpp`（暴力校验） |
| 复杂度 | O(n log n) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896>（题号 1009，作者 CAO, Peng；300 ms / 64 MB）
> 原文为英文，此处照录；题面版权归 PTA 及出题人所有。

### 题目描述

Given a list of N integers A₁, A₂, A₃, …, A_N, there's a famous problem to count the number of
inversions in it. An inversion is defined as a pair of indices i < j such that A_i > A_j.

Now we have a new challenging problem. You are supposed to count the number of **triple inversions**
in it. As you may guess, a triple inversion is defined as a triple of indices i < j < k such that
A_i > A_j > A_k. For example, in the list { 5, 1, 4, 3, 2 } there are 4 triple inversions, namely
(5,4,3), (5,4,2), (5,3,2) and (4,3,2).

To simplify the problem, the list A is given as a permutation of integers from 1 to N.

### 输入格式

Each input file contains one test case. For each case, the first line gives a positive integer N
in [3, 10⁵]. The second line contains a permutation of integers from 1 to N and each of the integer
is separated by a single space.

### 输出格式

For each case, print in a line the number of triple inversions in the list.

### 样例

```
输入：
22
1 2 3 4 5 16 6 7 8 9 10 19 11 12 14 15 17 18 21 22 20 13

输出：8
```

## 题意

给定 1..n 的一个排列，统计满足 `i < j < k` 且 `a_i > a_j > a_k` 的三元组个数。

## 思路

枚举中间的 j，把每个三元组唯一地归到它的"中间元素"上：

* `L[j]` = j 左边比 `a_j` 大的元素个数；
* `R[j]` = j 右边比 `a_j` 小的元素个数；

则以 j 为中间元素的三元组数 = `L[j] * R[j]`，答案 = `Σ_j L[j] * R[j]`。

两遍树状数组：

1. 从左往右扫，`L[j] = (j - 1) - query(a_j)`（已插入总数减去 ≤ a_j 的个数）；
2. 从右往左扫，`R[j] = query(a_j - 1)`。

## 验证

* 样例 `5 3 4 1 2` → 4（(5,3,1) (5,3,2) (5,4,1) (5,4,2)）；
* `verify.cpp` 自带 2000 组随机对拍（n ∈ [3,14]，暴力 O(n³) 对树状数组），全部通过。

## 文件

```
sol.cpp       树状数组题解
verify.cpp    O(n³) 暴力
samples/sample1.in / .out   自测样例：5 个数的排列 → 4
samples/official1.in / .out 官方样例：22 个数的排列 → 8
```
