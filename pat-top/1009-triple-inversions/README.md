# 1009 Triple Inversions · 三元逆序对

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1009 Triple Inversions（35 分） |
| 考点 | 树状数组、前后缀统计 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3）、`verify.cpp`（暴力校验） |
| 复杂度 | O(n log n) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805153092190208>（1009 Triple Inversions）
> 时限 300 ms / 内存 65536 KB；本题 35 分，作者 CAO, Peng
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given a list of N integers A_1, A_2, A_3,...A_N, there's a famous problem to count the number of inversions in it. An inversion is defined as a piar of indices i < j such that A_i > A_j.

Now we have a new challenging problem. You are supposed to count the number of triple inversions in it. As you may guess, a triple inversion is defined as a triple of indices i < j < k such that A_i > A_j > A_k. For example, in the list { 5, 1, 4, 3, 2 } there are 4 triple inversions, namely (5,4,3), (5,4,2), (5,3,2) and (4,3,2). To simplify the problem, the list A is given as a permutation of integers from 1 to N.

### 输入格式

Each input file contains one test case. For each case, the first line gives a positive integer N in [3, 10⁵]. The second line contains a permutation of integers from 1 to N and each of the integer is separated by a single space.

### 输出格式

For each case, print in a line the number of triple inversions in the list.

### 样例

输入：
```text
22
1 2 3 4 5 16 6 7 8 9 10 19 11 12 14 15 17 18 21 22 20 13
```

输出：
```text
8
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

## 实现要点

- 离散化 + 树状数组，下标从 1 开始；`query(x)` 统计 `≤ x` 的个数。
- `L[j] = (j-1) - query(a_j)`：用已插入总数减去 `≤ a_j`（含相等），才得到"严格大于"。
- `R[j] = query(a_j - 1)`：必须是严格小于，写成 `query(a_j)` 会把相等元素算进去。
- `n ≤ 10⁵`，答案量级约 `n³/6 ≈ 1.7×10¹⁴`，累加必须用 `long long`。

## 验证

* 样例 `5 3 4 1 2` → 4（(5,3,1) (5,3,2) (5,4,1) (5,4,2)）；
* `verify.cpp` 自带 2000 组随机对拍（n ∈ [3,14]，暴力 O(n³) 对树状数组），全部通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在样例 2 组（official1、sample1）上输出逐行一致，另在 25 组随机排列上与 O(n³) 暴力对拍零失败。

## 文件

```
sol.cpp       树状数组题解
sol.c         C11 实现（数组版树状数组）
sol.py        Python 3 实现（数组版树状数组，O(n log n)）
verify.cpp    O(n³) 暴力
samples/sample1.in / .out   自测样例：5 个数的排列 → 4
samples/official1.in / .out 官方样例：22 个数的排列 → 8
```
