# 1007 Red-black Tree · 红黑树计数

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1007 Red-black Tree（35 分） |
| 考点 | 树形 DP、黑高分层、卷积 |
| 代码 | `sol.cpp`（C++，O(N² log N)）/ `sol.c`（C11）/ `sol.py`（同 DP 的 Python 互验版）、`brute.cpp`（暴力） |
| 复杂度 | O(N² log N)，N ≤ 500 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805153880719360>（1007 Red-black Tree）
> 时限 150 ms / 内存 65536 KB；本题 35 分，作者 CAO, Peng
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

There is a kind of binary tree named **red-black tree** in the data structure. It has the following 5 properties:

- (1) Every node is either red or black.
- (2) The root is black.
- (3) All the leaves are NULL nodes and are colored black.
- (4) Each red node must have 2 black descends (may be NULL).
- (5) All simple paths from any node x to a descendant leaf have the same number of black nodes.

We call a non-NULL node an **internal node**. From property (5) we can define the **black-height** of a red-black tree as the number of nodes on the simple path from the root (excluding the root itself) to any NULL leaf (including the NULL leaf). And we can derive that a red-black tree with black height H has at least 2^H-1 internal nodes.

Here comes the question: given a positive N, how many distinct red-black trees are there that consist of exactly N internal nodes?

### 输入格式

Each input file contains one test case which gives a positive integer N (≤  500).

### 输出格式

For each case, print in a line the number of distinct red-black tees with N internal nodes. Since the answer may be very large, output the remainder of it divided by 1000000007 please.

### 样例

输入：
```text
5
```

输出：
```text
8
```

## 题意

统计**恰好 N 个内部结点**的红黑树形态数（结点不区分键值，只数形态与染色），
对 1e9+7 取模。红黑树定义：

1. 每个结点是红色或黑色；
2. 根是黑色；
3. 红结点的两个孩子都是黑色（叶子 NULL 视为黑色）；
4. 从任一结点到其所有 NULL 叶子的路径上黑结点数相同（黑高相同）。

## 思路

按**黑高**分层做树形卷积。定义 `f[h][n]`：黑高为 h、含 n 个内部结点的子树数
（根色任意）。

* `h = 1`：只有两种可能——空树（NULL）1 种；单个红结点 1 种（它的两个孩子是 NULL）。
* `h ≥ 2`：黑根 `b[h][n] = Σ_{i+j=n-1} f[h-1][i] · f[h-1][j]`；
  红根 `r[h][n] = Σ_{i+j=n-1} b[h][i] · b[h][j]`（红根的孩子必黑，且黑高不变）；
  `f[h] = b[h] + r[h]`。
* 整棵树的根必须是黑色，所以答案 = `Σ_{h ≥ 2} b[h][N]`。

h 的上界是 O(log N)（每层至少翻倍结点数），每层做两次 O(N²) 卷积，
总复杂度 O(N² log N)；N = 500 时很快。

## 实现要点

* `f[0] = 1` 表示空树，但空树只在 h = 1 时参与，因此循环从"黑根"开始累加；
* 每层结束后若 `b[h]` 全为 0，说明该黑高至少需要超过 N 个结点，更高层必然为 0，可以退出；
* 答案对 1e9+7 取模，乘法用 `long long`。

## 验证

* 样例 N = 5 → 8；
* 与暴力（枚举 n ≤ 10 的全部二叉树形态 × 全部合法染色）逐点一致：
  `1, 2, 2, 4, 8, 16, 33, 56, 90, 164`；
* N = 500 → 905984258，C++ 与 Python 版本结果一致。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致，且 N = 1…500 逐值三版结果相同。

## 文件

```
sol.cpp        C++ 题解
sol.c          C11 实现（同 DP，全局滚动数组）
sol.py         同 DP 的 Python 版（互验）
brute.cpp      暴力（n ≤ 10）
samples/official1.in / .out   官方样例 5 → 8
```
