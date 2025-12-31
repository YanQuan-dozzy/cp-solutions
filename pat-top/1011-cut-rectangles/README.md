# 1011 Cut Rectangles · 切矩形

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1011 Cut Rectangles（35 分） |
| 考点 | 多边形凸性判定、旋转/翻转枚举、拼接合法性 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3）、`gen.cpp`（正例/反例生成器） |
| 复杂度 | O(8 · n · m · (n + m)) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805152379158528>（1011 Cut Rectangles）
> 时限 200 ms / 内存 65536 KB；本题 35 分，作者 LIU, Rujia
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

When a rectangle is cut by a straight line, we can easily obtain two polygons as the result. But the reversed problem is harder: given two polygons, your task is to check whether or not they could be obtained by cutting a rectangle.

To give you more trouble, the input polygons are possibly moved, rotated (90 degrees, 180 degrees, or 270 degrees counter-clockwise), or even flipped (mirrored).

It is assumed that the original rectangle's edges are parallel to the axis.

### 输入格式

Each input file contains one test case. For each case, the first line gives a positive integer N (≤ 20), and then N pairs of polygons are given. Each polygon is described in the format:

k x_1 y_1 ⋯ x_k y_k

where k (2 < k ≤ 10) is the number of vertices on the polygon, and (x_i, y_i) (0 ≤ x_i, y_i ≤ 10⁸) are the coordinates of the vertices, given in either clockwise or counter-clockwise order.

Note: there is no redundant vertex. That is, it is guaranteed that all the vertices are distinct for each polygon, and that no three consecutive vertices are on the same line.

### 输出格式

For each pair of polygons, print in a line either `YES` or `NO` as the answer.

### 样例

输入：
```text
8
3 0 0 1 0 1 1
3 0 0 1 1 0 1
3 0 0 1 0 1 1
3 0 0 1 1 0 2
4 0 4 1 4 1 0 0 0
4 4 0 4 1 0 1 0 0
3 0 0 1 1 0 1
4 2 3 1 4 1 7 2 7
5 10 10 10 12 12 12 14 11 14 10
3 28 35 29 35 29 37
3 7 9 8 11 8 9
5 87 26 92 26 92 23 90 22 87 22
5 0 0 2 0 1 1 1 2 0 2
4 0 0 1 1 2 1 2 0
4 0 0 0 1 1 1 2 0
4 0 0 0 1 1 1 2 0
```

输出：
```text
YES
NO
YES
YES
YES
YES
NO
YES
```

## 题意

多组数据。每组给出两个多边形（顶点按顺时针或逆时针给出，不含三点共线）。
允许对第二个多边形做**平移、90° 整数倍旋转、翻转**，问能否把两块**不重叠**地
拼成一个**边平行于坐标轴的矩形**（矩形面积必须等于两块面积之和）。

输出 `YES` / `NO`。

## 思路

拼成矩形时，两块之间必然有一条完整的公共边，且这条边在最终矩形内部。
于是枚举：

1. 第二个多边形的 8 种刚体变换（4 种旋转 × 是否翻转）；
2. 两个多边形各自的一条边 `(a,b)` 与 `(c,d)`——要求长度相等、方向相反（贴合）；
3. 平移使 `d` 落在 `a` 上，按顺序拼出合并后的顶点序列；
4. 判定合并后的多边形是否恰好是轴对齐矩形。

判定（`isRect`）分四步，缺一不可：

* 先去重相邻重复点、去掉"直穿"的共线点；若出现"反向刺"（`dot < 0`）直接判非法；
* 剩余顶点必须恰好 4 个；
* 每个角都是严格左转（凸）且 `dot == 0`（直角）；
* 每条边都平行于坐标轴；
* 面积（叉积和）等于两块面积之和（防止"拼出矩形但有重叠/空洞"）。

## 实现要点

* 输入多边形方向不定，先统一成 CCW（有向面积为负则反转）；
* 顶点可能重复、可能有多点共线，`simplify` 统一清理后再判；
* 枚举贴合边时注意方向：q 的边要**反向**与 p 的边重合，平移量用 `a - d`；
* `long long` 存坐标与叉积（坐标可达 1e9，叉积 1e18 量级）。

## 验证

* 样例 8 组：6 个 `YES`（正方形 + 三角形、矩形切一刀、旋转/翻转后贴合等），
  2 个 `NO`（缺口无法补齐、拼出的不是矩形）；
* `gen.cpp` 生成随机正例（矩形随机切一刀）与随机反例，跑 `pos_*` / `neg_*` 数据集全部符合预期。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组（内含 8 个用例）上输出逐行一致。

## 文件

```
sol.cpp              题解（C++17）
sol.c                C11 实现（枚举 8 种变换 × 一条反向贴合边，暴力判定）
sol.py               Python 3 实现（同算法的纯枚举，规模 ≤ 20 足够）
gen.cpp              正例/反例生成器
samples/official1.in    官方样例 8 组
samples/official1.out   YES NO YES YES YES YES NO YES
```
