# 1003 Universal Travel Sites · 星际旅行最大流

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1003 Universal Travel Sites（35 分） |
| 考点 | 网络流、Dinic、字符串编号 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(V²E)，V ≤ 502、E ≤ 500（Dinic 在本题规模下远快于上界） |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805155688464384>（1003 Universal Travel Sites）
> 时限 200 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

After finishing her tour around the Earth, CYLL is now planning a universal travel sites development project.  After a careful investigation, she has a list of capacities of all the satellite transportation stations in hand.  To estimate a budget, she must know the minimum capacity that a planet station must have to guarantee that every space vessel can dock and download its passengers on arrival.

### 输入格式

Each input file contains one test case. For each case, the first line contains the names of the source and the destination planets, and a positive integer `N` ($$\le$$500).  Then `N` lines follow, each in the format: `source[i] destination[i] capacity[i]` where `source[i]` and `destination[i]` are the names of the satellites and the two involved planets, and `capacity[i]` $$>$$ 0 is the maximum number of passengers that can be transported at one pass from `source[i]` to `destination[i]`.  Each name is a string of 3 uppercase characters chosen from {A-Z}, e.g., ZJU.

Note that the satellite transportation stations have no accommodation facilities for the passengers.  Therefore none of the passengers can stay.  Such a station will not allow arrivals of space vessels that contain more than its own capacity.  It is guaranteed that the list contains neither the routes to the source planet nor that from the destination planet.

### 输出格式

For each test case, just print in one line the minimum capacity that a planet station must have to guarantee that every space vessel can dock and download its passengers on arrival.

### 样例

输入：
```text
EAR MAR 11
EAR AAA 300
EAR BBB 400
AAA BBB 100
AAA CCC 400
AAA MAR 300
BBB DDD 400
AAA DDD 400
DDD AAA 100
CCC MAR 400
DDD CCC 200
DDD MAR 300
```

输出：
```text
700
```

## 题意

给出源点星球、终点星球和 N 条有向航线（容量为单次可运送人数），求从源点到终点能同时运送的最大人数，即这张有向图的最大流。

## 思路

把每个星球名映射成编号，直接跑 Dinic 最大流。

本题唯一需要注意的是**先给所有出现的星球编号再建图**：如果边读取时动态扩表，容易把源点/终点之外的孤立点漏掉或让邻接表下标错位。

## 实现要点

* 名字只有 3 个大写字母，可以自己哈希成 26³ 的编号，也可以直接用 `unordered_map`；
* 读边时先记录原始三元组，等所有端点都注册进编号表后再统一 `addEdge`；
* 容量用 `long long`；反向边容量为 0；
* 只输出最大流数值，不需要输出方案。

## 验证

官方样例：EAR → MAR，容量 300/400/100/400/300/400/400/100/400/200/300 的网络，最大流 700（两条 400 的链路被 300 的入口卡住）。

## 文件

```
sol.cpp       C++17 题解
sol.c         C11 题解
sol.py        Python 3 题解
samples/official1.in / .out   官方样例
```
