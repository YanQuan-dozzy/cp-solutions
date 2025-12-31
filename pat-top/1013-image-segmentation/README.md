# 1013 Image Segmentation · 图像分割

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1013 Image Segmentation（35 分） |
| 考点 | 最小生成树、Kruskal、并查集 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3）、`brute.cpp`（独立实现 + 逐边校验）、`gen.cpp`（环面 8 邻域随机图） |
| 复杂度 | O(E log E)，E ≤ 4·Nv |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805151670321152>（1013 Image Segmentation）
> 时限 200 ms / 内存 65536 KB；本题 35 分，作者 ZHU, Jianke
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Image segmentation is usually formulated as a graph partition problem, where each segment corresponds to a connected component. Moreover, each pixel is the vertex of the graph. Each edge has a weight, which is a non-negative dissimilarity between neighboring pixels. So, the goal of image segmentation is to decompose the image graph into several disconnected components, where the elements in a component are similar and the elements in the different components are dissimilar.

The components are defined as follows:

- A component is made of a set of connected vertices;
- Any two components have no shared vertices;
- The dissimilarity D(C1, C2) of any two components C1 and C2 is larger than the confidence H of any of C1 and C2.
- The dissimilarity D(C1, C2) is defined to be the minimum edge weight of all the edges connecting C1 and C2, or infinity if no such edge exists;
- The confidence of a component C, H(C), is defined to be the maximum edge weight of the minimum spanning tree of C, plus a function f(C) = c/|C| where c is a positive constant and |C| is the size of the component C;
- A set of vertices must not be treated as a component if they can be partitioned into two or more components.

Your job is to write a program to list all the components.

### 输入格式

Each input file contains one test case.  For each case, the first line contains three integers: N_v (0 < N_v ≤ 1000), the total number of vertices (and hence the vertices are numbered from 0 to N_v -1); N_e, the total number of edges; and c, the constant in the function f(C).  Then N_e lines follow, each gives an adge in the format:

```
V1 V2 Weight
```


Note: it is guaranteed that each pixel has no more than 8 neighboring pixels.  The constant and all the weights are positive and are no more than 1000.

### 输出格式

For each case, list each component in a line.  The vertices in a component must be printed in increasing order, separated by one space with no extra space at the beginning or the end of the line.  The components must be listed in increasing order of their first vertex.

### 样例

**样例 1**

输入：
```text
10 21 100
0 1 10
0 3 60
0 4 90
1 2 90
1 3 50
1 4 200
1 5 86
2 4 95
2 5 5
3 4 95
3 6 15
3 7 101
4 5 500
4 6 100
4 7 101
4 8 101
5 7 300
5 8 50
6 7 90
7 8 84
7 9 34
```

输出：
```text
0 1 3 6
2 5 8
4
7 9
```

**样例 2**

输入：
```text
7 7 100
0 1 10
1 2 61
2 3 50
3 4 200
4 5 82
5 0 200
3 6 90
```

输出：
```text
0 1
2 3 6
4 5
```

## 题意

给定 Nv 个顶点、Ne 条带权无向边，以及常数 c。定义分量 C 的"内部差异"

```
Int(C) = C 的 MST 中最大边权（单点分量为 0）
H(C)   = Int(C) + c / |C|
```

按边权从小到大处理每条边 `(u, v, w)`：若 u、v 属于不同分量 Cu、Cv，且

```
w ≤ min(H(Cu), H(Cv))
```

则合并两个分量（否则该边永久丢弃，等价于"差异 D > 置信度 H"的判据）。
求最终分割出的所有连通块：每块内顶点按编号升序输出，块之间按"最小顶点"升序。

## 思路

这就是 Kruskal 的过程，只是"是否接受一条边"的判据换成了上面的不等式。
因为判据只依赖于分量的 `Int` 与大小，合并时可以 O(1) 维护：

```
Int(new) = max(Int(Cu), Int(Cv), w)
|new|    = |Cu| + |Cv|
H(new)   = Int(new) + c / |new|
```

处理顺序（边权升序）保证了：一条边被拒绝时，它两侧的分量之后只会变得"更大"，
不会重新接受它，所以贪心是自洽的。

## 实现要点

**输出顺序不能按并查集的根下标排。** 按大小合并后根是任意顶点，根小的分量不一定
最小顶点小。必须把每个分量的顶点收集起来，再按分量的**最小顶点**排序输出。
第一版就错在这里。

## 验证

* 两组样例通过；
* 800 组随机数据与暴力（独立实现 + 按定义逐边校验 `D > H`）对拍零失败；
* 边界：Nv = 1 无边、全孤立点、`w = c` 的临界合并/拒绝；
* Nv = 4096、约 1.6 万条边的极限数据 57 ms。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 2 组上输出逐行一致。

## 文件

```
sol.cpp      Kruskal + 并查集
sol.c        C11 实现（Kruskal + 并查集，分量按最小顶点排序）
sol.py       Python 3 实现（排序 + 并查集，输出顺序按最小顶点）
brute.cpp    暴力 / 校验器
gen.cpp      环面 8 邻域随机图生成器
samples/official1.in / .out   官方样例 1（10 点 21 边）
samples/official2.in / .out   官方样例 2（7 点 7 边，含大权边拒绝合并）
```
