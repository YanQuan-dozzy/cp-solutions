# 1010 Lehmer Code · Lehmer 码

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1010 Lehmer Code（35 分） |
| 考点 | 树状数组、离散化 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(n log n) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805152735674368>（1010 Lehmer Code）
> 时限 400 ms / 内存 65536 KB；本题 35 分，作者 LIU, Yaoting
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

According to Wikipedia: "In mathematics and in particular in combinatorics, the **Lehmer code** is a particular way to encode each possible permutation of a sequence of n numbers." To be more specific, for a given permutation of items {A_1, A_2, ⋯, A_n}, Lehmer code is a sequence of numbers {L_1, L_2, ⋯, L_n} such that L_i is the total number of items from A_i to A_n which are less than A_i. For example, given { 24, 35, 12, 1, 56, 23 }, the second Lehmer code L_2 is 3 since from 35 to 23 there are three items, { 12, 1, 23 }, less than the second item, 35.

### 输入格式

Each input file contains one test case. For each case, the first line gives a positive integer N (≤ 10⁵). Then N distinct numbers are given in the next line.

### 输出格式

For each test case, output in a line the corresponding Lehmer code. The numbers must be separated by exactly one space, and there must be no extra space at the beginning or the end of the line.

### 样例

输入：
```text
6
24 35 12 1 56 23
```

输出：
```text
3 3 1 0 1 0
```

## 题意

给定长度为 n 的序列（数值可能很大），对每个 i 输出 `L_i`：
从 `a_i` 到 `a_n` 中小于 `a_i` 的元素个数，即"右边比它小的数的个数"。
这组数就是排列的 Lehmer 码。

## 思路

从右往左扫描，用树状数组维护已经出现（即在 i 右侧）的元素名次：

* 离散化把任意值域压到 `1..n`；
* 对每个 `a_i`，查询名次严格小于它的已插入元素个数 → `L_i`；
* 再把 `a_i` 插入树状数组。

## 实现要点

- 倒序扫描，树状数组里只放"右侧已出现"的元素名次，这样 `L_i` 天然只统计右边。
- `L_i = query(rank_i - 1)` 之后立刻 `add(rank_i, 1)`，顺序不能反。
- 离散化用 `sort + unique + lower_bound`，让名次落在 `1..n` 上，省掉值域大小。
- 按输入顺序输出，空格分隔，行末不留空格。

## 验证

* 样例 `3 1 4 2 5` → `2 0 1 0 0`；
* 与 O(n²) 双重循环在随机数据上对拍一致。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组与自测样例 1 组上输出逐行一致。

## 文件

```
sol.cpp       树状数组 + 离散化
sol.c         C11 实现（树状数组 + sort/bsearch 离散化）
sol.py        Python 3 实现（手写树状数组 + bisect 离散化）
samples/sample1.in / .out   自测样例：5 个数 → 2 0 1 0 0
samples/official1.in / .out 官方样例：6 个数 → 3 3 1 0 1 0
```
