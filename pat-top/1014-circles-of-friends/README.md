# 1014 Circles of Friends · 朋友圈与直径

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1014 Circles of Friends（35 分） |
| 考点 | 并查集、多源 BFS、图的连通分量 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(N·(N + K))，N ≤ 1000（每点一次 BFS） |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805151343165440>（1014 Circles of Friends）
> 时限 1000 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

A circle of friends is a network of friend relationships. If A is a friend of B, then B is considered a friend of A no matter B admits or not, and they are said to belong to the same circle. Here we assume that friendship is transitive, that is, if A is a friend of B, and B is a friend of C, then A is a friend of C and the three of them all belong to the same circle.

On the other hand, A is not so close to C as B is. We define the distance D(X, Y) between two friends X and Y as the minimum number of friends between them. For example, D(A, B) = 0, and D(C, A) = 1. The diameter of a friends circle is the maximum distance between any pair of friends in the circle.

Now given some people's relationships, you are supposed to find the number of friends circles and the circle with the largest diameter.

### 输入格式

Each input file contains one test case. For each case, the first line gives an integer $$N$$ ($$2 \le N \le 1000$$), which is the total number of people involved, and hence they are numbered from 1 to $$N$$. Then $$N$$ lines follow, each in the format:

$$k$$ $$p_1$$ ... $$p_k$$

where $$k$$ ($$0 \le k < min(10, N)$$) is the number of friends and $$p_1$$ to $$p_k$$ (if $$k>0$$) are the friends' indices. The $$i$$-th line corresponds to the $$i$$-th person. All the numbers in a line are separated by spaces. It is guaranteed that no one is given as a friend of oneself.

### 输出格式

For each case, print in a line the number of friends circles, and the largest diameter, separated by exactly one space.

### 样例

输入：
```text
17
2 15 12
1 17
2 16 9
1 8
4 10 13 15 14
0
2 11 14
1 4
2 2 3
2 13 11
2 15 7
2 1 14
2 5 15
0
0
1 3
1 2
```

输出：
```text
4 3
```

## 题意

给出 N 个人之间的好友关系（无向，好友关系可传递），求朋友圈的个数，以及所有朋友圈中**直径最大**的那个直径。距离 D(X,Y) 定义为两人之间「隔了几个好友」，即边数减一：直接好友 D = 0。

## 思路

好友关系是等价关系，先用并查集求出连通分量个数 = 朋友圈个数。

直径按定义是「分量内任意两点距离的最大值」，而 D 是边数减一，所以对每个分量做**从每个点出发的 BFS**，取所有最短路边数的最大值 `maxd`，该分量的直径就是 `max(maxd - 1, 0)`（单点分量没有路，直径算 0）。所有分量的最大值就是答案。

## 实现要点

* 输入的每一行给出 i 的好友列表，关系是对称的，但输入可能只写一边，建图要双向加边；
* 并查集合并时直接按输入行合并即可，不必额外去重；
* BFS 只需在所属分量内部做，用「当前点出发的最远距离」求偏心距；
* 单点分量的直径是 0，不要算成 -1。

## 验证

官方样例：17 人 → `4 3`（4 个朋友圈，最大直径 3，即相距 4 条边）。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.041 s / 0.8 MB，提交号 `2127593108642926592`。
