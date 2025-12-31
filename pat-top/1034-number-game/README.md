# 1034 Number Game · 数字游戏最短路

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1034 Number Game（35 分） |
| 考点 | BFS、隐式图、值域截断 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(值域 × 3)，值域取 6×10⁵ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1697152161245261825>（1034 Number Game）
> 时限 150 ms / 内存 65536 KB；本题 35 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

A number game is to start from a given number $$A$$, and to reach the destination number $$B$$ by a sequence of operations.

For the current number $$X$$, there are 3 types of operations:
- $$X=X+1$$
- $$X=X-1$$
- $$X=X\times N$$

Your job is to find the minimum number of steps required to reach $$B$$ from $$A$$.

### 输入格式

Each input file contains several test cases.  The first line gives a positive integer K ($$\le$$10) which is the total number of cases.  For each case, three  integers are given: $$A$$, $$B$$ and $$N$$, where $$-10^5 \le A, B \le 10^5$$ and $$1<N<10$$.  All the numbers in a line are separated by a space.

### 输出格式

For each test case, print in a line the minimum number of steps required to reach $$B$$ from $$A$$.

### 提示

Case 1: $$(3\times 2\times 2)-1=11$$

Case 2: $$(-5+1)\times 3 = -12$$

Case 3: $$(((-2+1+1+1+1+1)\times 7 -1)\times 7 +1+1+1)\times 7-1 = 1000$$

### 样例

输入：
```text
3
3 11 2
-5 -12 3
-2 1000 7
```

输出：
```text
3
2
13
```

## 题意

从 A 出发，每次可以 `+1`、`−1` 或 `×N`（1 < N < 10），求到达 B 的最少步数。多组询问（K ≤ 10）。

## 思路

三种操作的代价都是 1，直接在整数轴上做 BFS（隐式图最短路）。值域截断在 `[−3×10⁵, 3×10⁵]`：乘 N 只会让绝对值变大，最优解不会跑到目标之外很远，所以这个范围足够。

每组询问重新初始化 visited 数组即可（BFS 队列用数组手写，避免 `queue` 的开销）。

## 实现要点

* BFS 是「边权为 1」的最短路，别用 Dijkstra；
* 负数下标要加偏移量；
* `×N` 的结果可能越界，要判范围；
* 多组数据，距离数组每次重置。

## 验证

官方样例 `3 / 3 11 2 / −5 −12 3 / −2 1000 7` → `3 2 13`。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.023 s / 5.2 MB，提交号 `2127594036625915904`。
