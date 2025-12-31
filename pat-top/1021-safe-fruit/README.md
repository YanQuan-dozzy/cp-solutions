# 1021 Safe Fruit · 安全水果（最大独立集）

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1021 Safe Fruit（35 分） |
| 考点 | 最大独立集、分支限界、字典序/价格打破平局 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | 分支限界，最坏指数级，实际在 N,M ≤ 100 的稀疏冲突图上很快 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805149506060288>（1021 Safe Fruit）
> 时限 4000 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

There are a lot of tips telling us that some fruits must not be eaten with some other fruits, or we might get ourselves in serious trouble. For example, bananas can not be eaten with cantaloupe (哈密瓜), otherwise it will lead to kidney deficiency (肾虚).

Now you are given a long list of such tips, and a big basket of fruits. You are supposed to pick up those fruits so that it is safe to eat any of them.

### 输入格式

Each input file contains one test case. For each case, the first line gives two positive integers: N, the number of tips, and M, the number of fruits in the basket. both numbers are no more than 100.

Then two blocks follow. The first block contains N pairs of fruits which must not be eaten together, each pair occupies a line and there is no duplicated tips; and the second one contains M fruits together with their prices, again each pair in a line. To make it simple, each fruit is represented by a 3-digit ID number. A price is a positive integer which is no more than 1000. All the numbers in a line are separated by spaces.

### 输出格式

For each case, first print in a line the maximum number of safe fruits. Then in the next line list all the safe fruits, in increasing order of their ID's. The ID's must be separated by exactly one space, and there must be no extra space at the end of the line. Finally in the third line print the total price of the above fruits. Since there may be many different solutions, you are supposed to output the one with a maximum number of safe fruits. In case there is a tie, output the one with the lowest total price. It is guaranteed that such a solution is unique.

### 样例

输入：
```text
16 20
001 002
003 004
004 005
005 006
006 007
007 008
008 003
009 010
009 011
009 012
009 013
010 014
011 015
012 016
012 017
013 018
020 99
019 99
018 4
017 2
016 3
015 6
014 5
013 1
012 1
011 1
010 1
009 10
008 1
007 2
006 5
005 3
004 4
003 6
002 1
001 2
```

输出：
```text
12
002 004 006 008 009 014 015 016 017 018 019 020
239
```

## 题意

给出若干「不能同吃」的水果对，以及篮子里每种水果的价格。选一个**两两都不冲突**的水果子集，先要求数量最多，数量相同时要求总价最低（题目保证这样的解唯一）。按 ID 升序输出这些水果和总价。

## 思路

把水果看成点、冲突看成边，问题就是**最大独立集**，并在同规模下取最小点权和。

用分支限界搜索：每次在剩余可选点里挑**度数最大**的点 v（度数大 → 选它能一次排除很多点，剪枝最强）：

* 选 v：把 v 及其所有邻居移出可选集，计数 +1、价格加上 v；
* 不选 v：只把 v 移出可选集。

剪枝用「已选数 + 剩余可选数 < 当前最优规模」，以及规模相同时「当前价格 ≥ 当前最优价格」。

注意输出要求 ID 升序（不是 3 位字符串字典序以外的顺序），价格是该子集的和。

## 实现要点

* 冲突对里的水果可能不在篮子里，建图前要用 ID→下标映射过滤；
* 列表按 ID 数值升序排序后输出，行尾不能有空格；
* 「数量优先、价格其次」是字典序比较，剪枝下界也要按这个顺序写；
* 图的规模小（≤100 点、≤100 条边），不需要更复杂的最大团算法。

## 验证

官方样例：16 条禁忌、20 种水果 → `12`，水果列表 `002 004 006 008 009 014 015 016 017 018 019 020`，总价 `239`。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.002 s / 0.6 MB，提交号 `2127595458942144512`。
