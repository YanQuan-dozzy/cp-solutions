# 1001 Battle Over Cities - Hard Version

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1001（35 分） |
| 考点 | 最小生成树、Kruskal、枚举 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(N M α(N) + M log M) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805156657348608>（1001 Battle Over Cities - Hard Version）
> 时限 800 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

It is vitally important to have all the cities connected by highways in a war.  If a city is conquered by the enemy, all the highways from/toward that city will be closed.  To keep the rest of the cities connected, we must repair some highways with the minimum cost.  On the other hand, if losing a city will cost us too much to rebuild the connection, we must pay more attention to that city.

Given the map of cities which have all the destroyed and remaining highways marked, you are supposed to point out the city to which we must pay the most attention.

### 输入格式

Each input file contains one test case. Each case starts with a line containing 2 numbers `N` (≤500), and `M`, which are the total number of cities, and the number of highways, respectively.  Then `M` lines follow, each describes a highway by 4 integers: `City1 City2 Cost Status` where `City1` and `City2` are the numbers of the cities the highway connects (the cities are numbered from 1 to `N`), `Cost` is the effort taken to repair that highway if necessary, and `Status` is either 0, meaning that highway is destroyed, or 1, meaning that highway is in use.

Note: It is guaranteed that the whole country was connected before the war.

### 输出格式

For each test case, just print in a line the city we must protest the most, that is, it will take us the maximum effort to rebuild the connection if that city is conquered by the enemy.

In case there is more than one city to be printed, output them in increasing order of the city numbers, separated by one space, but no extra space at the end of the line.  In case there is no need to repair any highway at all, simply output 0.

### 样例

**样例 1**

输入：
```text
4 5
1 2 1 1
1 3 1 1
2 3 1 0
2 4 1 1
3 4 1 0
```

输出：
```text
1 2
```

**样例 2**

输入：
```text
4 5
1 2 1 1
1 3 1 1
2 3 1 0
2 4 1 1
3 4 2 1
```

输出：
```text
0
```

## 题意

给定城市、公路的修复代价和状态（已存在 / 已毁）。若某个城市被攻占，求修复剩余城市连通所需的最小代价。输出代价最大的城市；若并列按编号升序，若最大代价为 0 输出 0。

## 思路

枚举被攻占的城市，跳过与它相连的所有公路。把已存在公路的代价视为 0，已毁公路用原代价，做 Kruskal。剩余 N-1 个城市需要 N-2 条边；无法连通则代价为无穷大。

## 实现要点

预先按代价排序一次，之后每个城市只需线性扫描边表。注意 N=2 时剩余单城天然连通，以及最大代价为 0 时要输出 0。

## 验证

官方样例通过。三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在样例 4 组（official1–2、sample1–2）上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解
sol.c      C11 实现（手写并查集 + qsort 边表，同 Kruskal 枚举）
sol.py     Python 3 实现（快速 IO、列表并查集，同算法）
samples/   官方样例 2 组（official1…2）；自测样例 2 组（sample1…2）
```
