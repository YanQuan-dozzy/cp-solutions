# 1016 Uniqueness of MST · 最小生成树唯一性

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1016 Uniqueness of MST（35 分） |
| 考点 | Kruskal、并查集、等权边分组 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(M log M + M α(N)) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805150751768576>（1016 Uniqueness of MST）
> 时限 400 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given any weighted undirected graph, there exists at least one minimum spanning tree (MST) if the graph is connected. Sometimes the MST may not be unique though. Here you are supposed to calculate the minimum total weight of the MST, and also tell if it is unique or not.

### 输入格式

Each input file contains one test case. Each case starts with a line containing 2 numbers N ($$\le$$ 500), and M, which are the total number of vertices, and the number of edges, respectively. Then M lines follow, each describes an edge by 3 integers:
```
V1 V2 Weight
```
where `V1` and `V2` are the two ends of the edge (the vertices are numbered from 1 to N), and `Weight` is the positive weight on that edge. It is guaranteed that the total weight of the graph will not exceed $$2^{30}$$.

### 输出格式

For each test case, first print in a line the total weight of the minimum spanning tree if there exists one, or else print `No MST` instead. Then if the MST exists, print in the next line `Yes` if the tree is unique, or `No` otherwise. There there is no MST, print the number of connected components instead.

### 样例

**样例 1**

输入：
```text
5 7
1 2 6
5 1 1
2 3 4
3 4 3
4 1 7
2 4 2
4 5 5
```

输出：
```text
11
Yes
```

**样例 2**

输入：
```text
4 5
1 2 1
2 3 1
3 4 2
4 1 2
3 1 3
```

输出：
```text
4
No
```

**样例 3**

输入：
```text
5 5
1 2 1
2 3 1
3 4 2
4 1 2
3 1 3
```

输出：
```text
No MST
2
```

## 题意

给定带权无向图（N ≤ 500），求最小生成树的总权；若 MST 不唯一要指出，若图不连通则输出 `No MST` 和连通分量个数。

## 思路

先 Kruskal 求 MST 的权值和，顺便得到连通分量数：若最终合并次数 < N-1，输出 `No MST` 和分量数。

唯一性判定按**同权边分组**做：把边按权值排序后，取出一组权值相同的边，先用当前并查集判断每条边是否连接两个不同的分量（跨分量边）。再用一个「临时并查集」把这组里所有跨分量边依次合并——如果某条跨分量边的两端在临时并查集里已经连通，说明这一层里存在环，即可以用这一组里的另一条边替换，MST 就不唯一。

## 实现要点

* 只能在**同一权值组内**判断环，跨权值组不构成替换关系；
* 临时并查集只需要在组内用，组处理完再把跨分量边真正并入主并查集；
* 注意重边（两端相同、权值相同）也会触发不唯一；
* 权值和不超过 2³⁰，用 `long long` 更保险。

## 验证

官方样例 1 → `11 Yes`；样例 2（同权 1 的边成环）→ `4 No`；样例 3（不连通）→ `No MST` + `2`。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
samples/official3.in / .out   官方样例 3
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.027 s / 2.0 MB，提交号 `2127593200608854016`。
