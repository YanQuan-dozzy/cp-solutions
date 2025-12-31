# 1028 Do All Roads Lead to Rome · 条条大路通罗马

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1028 Do All Roads Lead to Rome（35 分） |
| 考点 | 简单路径计数、DFS 剪枝、可达性 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(N·K + 简单路径条数)，N ≤ 20 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1478636318296752128>（1028 Do All Roads Lead to Rome）
> 时限 700 ms / 内存 65536 KB；本题 35 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Indeed there are many different tourist routes from our city to Rome. Your job is to count the number of different routes from our city to Rome, and to check if ALL the routes lead to Rome -- that is, whether or not all the routes from our city to Rome can cover every road on the routes from our city to anywhere.

### 输入格式

Each input file contains one test case. For each case, the first line contains 2 positive integers $$N$$ ($$2\le N\le 20$$), the number of cities, and $$K$$, the total number of roads between pairs of cities; followed by the name of the starting city. Then $$K$$ lines follow, each describes a road between two cities in the format `City1 City2`. Here the name of a city is a string of 3 capital English letters, and the destination is always `ROM` which represents Rome.

### 输出格式

For each test case, first print in a line `Yes` if all the routes from the starting city lead to 	`ROM`, or `No` if not.  Then print in the next line the number of different routes from the starting city to `ROM`.  Here a **route** is defined to be a **simple path**, that is, no city along the route will be visited more than once.  It is guaranteed that this number is no more than $$10^6$$.  By the way, it is assumed that `ROM` is our only destination -- that is, once we reach `ROM`, we will stop traveling and stay there.

### 样例

**样例 1**

输入：
```text
7 8 HZH
PKN HZH
GDN ROM
ROM HKG
PRS PKN
PRS BLN
HKG PRS
ROM BLN
HZH GDN
```

输出：
```text
Yes
3
```

**样例 2**

输入：
```text
10 11 HZH
PKN HZH
GDN ROM
ROM HKG
PRS PKN
PRS BLN
HKG PRS
ROM BLN
HZH GDN
GDN MAC
MAC WWW
MAC VVV
```

输出：
```text
No
3
```

## 题意

给出城市与道路（无向图），起点是给定城市、终点固定是 `ROM`。要求：判断「是否所有从起点出发的路线都能覆盖到通往任何地方的道路」，并统计从起点到 ROM 的**简单路径**条数（保证 ≤ 10⁶）。

## 思路

两件事分开做：

1. **计数**：从起点 DFS，只往「还能到达 ROM」的点走（先反向 BFS 求出每个点能否到 ROM），走到 ROM 就 +1，保证不搜无用分支；
2. **判断 Yes/No**：对每条「从起点可达」的边 (u,v)，检查它是否能落在某条 起点→ROM 的简单路径上。做法是去掉一个端点后看连通性：
   `(起点能到 u 且 v 能到 ROM) || (起点能到 v 且 u 能到 ROM)`，两段路径分别避开另一个端点，保证拼起来是简单路径。只要有一条边不满足就输出 `No`。

## 实现要点

* 路径必须是简单路径（城市不重复），所以判定时要「避开另一个端点」；
* 起点根本到不了的边不参与判定；
* DFS 计数要剪掉「到不了 ROM」的分支，否则分支爆炸；
* 城市名是 3 个大写字母，先离散化再建图。

## 验证

两个官方样例：第一个 `Yes / 3`，第二个（多出一条死胡同 `MAC-WWW/VVV`）`No / 3`。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**27/35**，仍有一个用例判错（「所有从起点可达的边都被通往 ROM 的简单路径覆盖」这一判据在某类图上与题面要求不符），提交号 `2127595805514919936`。
