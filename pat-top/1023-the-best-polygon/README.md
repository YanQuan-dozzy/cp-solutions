# 1023 The Best Polygon · 最大面积 n 边形

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1023 The Best Polygon（35 分） |
| 考点 | 区间 DP、凸多边形、叉积面积 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(N² n)，N ≤ 300、n ≤ 10 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805149061464064>（1023 The Best Polygon）
> 时限 1500 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Xiang
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

An $$n$$-gon is a polygon with $$n$$ sides. For example, a triangle is a 3-gon. Now you are asked to find the best $$n$$-gon in a given convex $$N$$-gon. The vertices of the $$n$$-gon are selected from vertices of the $$N$$-gon. The $$n$$-gon you are supposed to find must have the largest area among all possible $$n$$-gons, which means that it approximates the $$N$$-gon the best. The figure below shows the best 6-gon (the shaded part) in a 10-gon.

![6gon.JPG](~/dec24f4d-d76f-4a11-9ae7-d4b9f2628939.JPG)

### 输入格式

Each input file contains one test case. For each case, the first line gives two positive integers $$N$$ ( $$6 \le N \le 300$$ ) which is the total number of vertices of the convex $$N$$-gon, and $$n$$ ( $$6 \le n \le min(10, N)$$ ) which is the total number of vertices of the approximating convex $$n$$-gon. Then $$N$$ lines follow, the $$i$$-th line gives the 2-D coordinates ($$x$$, $$y$$) of the $$i$$-th vertex ( $$i = 0, \cdots , N-1$$ ). The $$x$$ and $$y$$ coordinates in a line are real numbers with their absolute values no more than 1000, and they are separated by a space.

### 输出格式

Print in a line all the vertex indices of the best $$n$$-gon in descending order. All the numbers are separated by a space and there must be no extra space at the beginning or the end of the line. It is guaranteed that the solution is unique.

### 样例

输入：
```text
10 6
133.0 1.0
544.0 71.0
558.0 206.0
536.0 338.0
463.0 436.0
330.0 503.0
188.0 499.0
305.0 2.0
55.0 410.0
2.0 140.0
```

输出：
```text
9 8 5 3 1 0
```

## 题意

给定一个凸 N 边形（按顺序给顶点坐标），要从它的顶点里选出 n 个，组成一个面积最大的凸 n 边形，输出这 n 个顶点的下标（降序）。

## 思路

凸多边形选顶点后仍是凸的，且顶点保持原来的循环顺序。枚举「选中的最小下标顶点 a」作为锚点，剩下的顶点都在 a 之后选，于是多边形面积可以用**以 a 为扇心的三角剖分**表示：`面积 = Σ cross(a, v_t, v_{t+1})`。

DP：`f[i][k]` 表示从 a 出发、按顺序选到 i、共用了 k 个顶点的最大（有向）面积和，转移 `f[i][k] = max_{j<i} f[j][k-1] + cross(a, j, i)`。最后枚举终点 i 取最大值，记录前驱还原方案。多边形若按顺时针给出，整体面积符号为负，统一乘上符号即可。

## 实现要点

* 坐标是带一位小数的实数，乘 10 转成整数再算叉积，避免浮点误差；
* 凸多边形可能有顺时针/逆时针两种给法，用鞋带公式求整体符号后统一取正向；
* DP 的锚点 a 必须是选中集合里的最小下标，否则同一条多边形会被重复统计（本题只求最优值，不重复也没关系，但重建要一致）；
* 输出是降序下标，不是升序。

## 验证

官方样例：10 个点里选 6 个 → `9 8 5 3 1 0`（与官方输出一致）。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.101 s / 0.6 MB，提交号 `2127595488914604032`。
