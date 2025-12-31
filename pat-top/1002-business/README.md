# 1002 Business · 项目排期最大利润

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1002 Business（35 分） |
| 考点 | 排序、背包 DP、状态剪枝 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(N · S)（S 为可达到的累计天数状态数，N ≤ 50） |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805156145643520>（1002 Business）
> 时限 800 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

As the manager of your company, you have to carefully consider, for each project, the time taken to finish it, the deadline, and the profit you can gain, in order to decide if your group should take this project. For example, given 3 projects as the following:

- Project[1] takes 3 days, it must be finished in 3 days in order to gain 6 units of profit.
- Project[2] takes 2 days, it must be finished in 2 days in order to gain 3 units of profit.
- Project[3] takes 1 day only, it must be finished in 3 days in order to gain 4 units of profit.

You may take Project[1] to gain 6 units of profit. But if you take Project[2] first, then you will have 1 day left to complete Project[3] just in time, and hence gain 7 units of profit in total. Notice that once you decide to work on a project, you have to do it from beginning to the end without any interruption.

### 输入格式

Each input file contains one test case. For each case, the first line gives a positive integer $$N$$ ($$\le 50$$), and then followed by $$N$$ lines of projects, each contains three numbers $$P$$, $$L$$, and $$D$$ where $$P$$ is the profit, $$L$$ the lasting days of the project, and $$D$$ the deadline. It is guaranteed that $$L$$ is never more than $$D$$, and all the numbers are non-negative integers.

### 输出格式

For each test case, output in a line the maximum profit you can gain.

### 样例

输入：
```text
4
7 1 3
10 2 3
6 1 2
5 1 1
```

输出：
```text
18
```

## 题意

有 N 个项目，每个项目给出利润 P、耗时 L、截止日 D。选定若干项目后必须一个接一个连续做完，某个项目只要在它的截止日前完工就算完成（可以一天都不空闲，也可以有空闲）。求最大总利润。

## 思路

按截止日升序排序后做「时间轴 DP」：`dp[t]` 表示到当前项目为止、共花掉恰好 t 天时的最大利润。对每个项目，要么不做（状态原样保留），要么把它接在当前已用时间之后——前提是 `t + L ≤ D`，转移到 `dp'[t + L]`。

因为所有项目的时间可以任意穿插空闲，只要按截止日处理就能保证接上去的项目不违反截止期，这是本题最关键的排序依据。转移后用「时间越大、利润越小则必被支配」的单调性剪枝，状态数会非常少。

## 实现要点

* 按 D 升序排序，不能按 L 或 P 排；
* 状态是「已用天数」而不是「第几天」，因为空闲可以随便插入，只要不超过截止日；
* 用 `map` 保存稀疏状态，并在每轮把被支配的状态删掉（t 更大而利润不更大），N = 50 时状态量很小；
* 全部项目利润为 0 时答案是 0。

## 验证

官方样例：4 个项目 → 18（7+10+... 的最优组合是项目 2、3、4 共 18）。

## 文件

```
sol.cpp       C++17 题解
sol.c         C11 题解
sol.py        Python 3 题解
samples/official1.in / .out   官方样例
```
