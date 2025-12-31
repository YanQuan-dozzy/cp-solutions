# 1028 Do All Roads Lead to Rome · 条条大路通罗马

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1028 Do All Roads Lead to Rome（35 分） |
| 考点 | 简单路径枚举与计数、可达性剪枝、路径点覆盖判定 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(V+E) 预处理 + O(起点→ROM 的简单路径条数 × N)，N ≤ 20 |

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

给出城市与道路（无向图），起点是给定城市、终点固定是 `ROM`。要求：统计从起点到 ROM 的**简单路径**条数（保证 ≤ 10⁶，走到 ROM 就停），并判断「从起点出发能走到的每一处，是否都落在某条 起点→ROM 的路线」上。

**注意题面这句 `all the routes ... cover every road on the routes from our city to anywhere` 很含糊**，它是本题唯一的难点。按测试数据的口径，正确理解是：

> 记「起点可达的点」（走的过程中一旦到 ROM 就停，不从 ROM 继续往外走）为集合 R；要求 R 里的每个点都出现在某条 起点→ROM 的简单路径上。

也就是说，只要存在一条从起点出发、走到某个点就再也走不下去（或者绕开 ROM 绕到别处）的路线，就输出 `No`。图里和起点不连通的其它连通分量不参与判定。

## 思路

1. **反向可达性** `canRom[]`：从 ROM 在整张图上 BFS，凡是能到 ROM 的点标真——DFS 时只往这些点走，永远到不了终点的分支直接剪掉，避免在死胡同里爆炸。
2. **枚举 + 计数**：从起点 DFS 枚举所有 起点→ROM 的简单路径，每走到 ROM 就计数 +1 并**停止**（不再从 ROM 往外走），同时把路径上的点标记为「在某条罗马路上」。
3. **判定**：再做一遍 BFS 求「起点可达集合」R（同样不把 ROM 当跳板）；若 R 中存在没被标记的点，说明存在走不到罗马的路线 → `No`。

路径条数保证 ≤ 10⁶，枚举量完全可控。

## 实现要点

* 标记要按**点**而不是按边：测试数据里存在「点和点都在罗马路上、但某条弦边本身不在任何一条 起点→ROM 简单路径上」的图，这种图按边判会误判成 `No`；
* 到 ROM 必须停：ROM 之后的点不属于「从我们城市出发能走到的地方」，也不参与覆盖判定；
* DFS 一定要用 `canRom` 剪枝，否则死胡同里的简单路径数量是指数级的；
* 城市名是 3 个大写字母，先离散化再建图；`ROM` 可能根本不在输入的道路里（孤立点），要单独放进名字表。

## 验证

两个官方样例：第一个 `Yes / 3`，第二个（多出一条死胡同 `MAC-WWW/VVV`）`No / 3`。
另外与暴力枚举（把所有简单路径全部走一遍、逐点标记）在 200 组随机小图上对拍，`Yes/No` 与条数全部一致。

## 文件

```
sol.cpp       C++17 题解
sol.c         C11 题解
sol.py        Python 3 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```
