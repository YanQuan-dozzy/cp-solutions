# 1019 Separate the Animals · 用障碍隔开动物

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1019 Separate the Animals（35 分） |
| 考点 | 状态压缩、连通块枚举、洪水填充 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | 枚举连通障碍集（≤ 36 格中取 ≤ 12 格），最坏约 10⁶ 量级状态，格子最大 6×6 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805149963239424>（1019 Separate the Animals）
> 时限 1500 ms / 内存 65536 KB；本题 35 分，作者 LIU, Rujia
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

There are some animals in a zoo which can be described as a grid with N rows and M columns. Your task is to place some obstacles so that no pairs of animals can reach each other.

Two animals can **reach each other** if and only if their cells are **4-connected**. For example, in Figure 1, the central blue cell can be reached by the four red cells, and cannot be reached by the other four white cells.

![sep1.JPG](~/0eba9ce1-1391-424e-ab2c-2e67cea8a90c.JPG)

Figure 1

What is more, you must put obstacles in exactly K cells, which are 4-connected and form exactly H holes. Here a **hole** is defined as a 4-connected part with finitely many open cells while the zoo is placed in an infinite open grid. For example, there are 2 holes (the green and the yellow areas) in Figure 2.

![sep2.JPG](~/be0f6b32-a181-4ee7-8410-0899291ce154.JPG)

Figure 2

For the following grid with two animals:

![sep3.jpg](~/5265c6d9-1a9a-4ab1-8eb8-f880f8add579.jpg)

Figure 3

If K = 8 and H = 1, one way to separate them is the following:

![sep4.jpg](~/0c3939f3-ba1e-46cd-a677-a9e122fd7202.jpg)

Figure 4

Figure 5 is illegal because it contains no hole.

![sep5.jpg](~/5dbbae27-6155-480a-a7b9-48007deb653c.jpg)

Figure 5

Figure 6 is also illegal because the obstacles are not 4-connected.

![sep6.jpg](~/927e59e8-4c19-4d77-8bc4-df2486228b50.jpg)

Figure 6

Given some animals, you are supposed to count the number of different solutions.

### 输入格式

Each input file contains one test case. For each case, the first line gives four integers: N, M, K, H (2 $$\le$$ N, M $$\le$$ 6; 1 $$\le$$ K $$\le$$ 12; 0 $$\le$$ H $$\le$$ 2). All the numbers are separated by spaces.

Then N lines follow, each contains M characters, which are either `.` or `O`, representing an open cell or an animal, respectively. There will be at least 2 animals.

### 输出格式

For each case, print a single line containing a single integer: the number of solutions.

### 样例

输入：
```text
3 5 8 1
...O.
.O...
.....
```

输出：
```text
8
```

## 题意

N×M 的动物园里有若干动物（`O`），要求恰好放 K 个障碍（`#`），这些障碍必须 4-连通，并且恰好围出 H 个「洞」（在无限大的开放网格里有限的开放区域）。同时任意两只动物不能 4-连通（可以经过动物园外的区域绕过去，所以连到边界外的开放格全部算同一个区域）。求方案数。

## 思路

障碍总数只有 ≤ 12、格子 ≤ 36，可以直接**枚举所有「大小不超过 K 的连通格子集」**，每个集合用 36 位掩码表示，用哈希表去重后按掩码做 BFS 扩展（每次加入一个与当前集合相邻的格子），保证每个连通集合只被扩展一次。

枚举到大小恰为 K 时判定：

1. 先把所有**与边界连通的开放格**并成一个「外部无限区域」；
2. 剩下的每个开放连通块就是一个「洞」，洞数必须等于 H；
3. 每只动物都必须落在不同的区域里（外部区域最多 1 只，每个洞最多 1 只）；
4. 障碍不能压在动物格上（扩展时直接屏蔽动物格）。

洪水填充用位运算邻接掩码做，单次判定很快。

## 实现要点

* “洞”的判定必须从边界往外扩，只有**不接触边界**的开放连通块才算洞；
* 枚举连通集合时若用「只按递增下标加入」的经典剪枝会漏解（连通集不一定能按下标递增构造），这里改成按掩码哈希去重，保证不重不漏；
* 障碍不能覆盖动物格，枚举时把动物格从候选里屏蔽；
* 样例 `3 5 8 1` 的答案是 8，可以用暴力枚举 C(15,8) 全部子集交叉验证。

## 验证

官方样例 `3 5 8 1` + 图 3 的布局 → 8（与 Python 暴力枚举 C(15,8)=6435 个障碍集的结果一致）；6×6、K=12 的极端数据约 0.5 s 内出解。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.188 s / 24.7 MB，提交号 `2127594889984774144`。
