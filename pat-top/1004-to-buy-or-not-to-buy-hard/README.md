# 1004 To Buy or Not to Buy - Hard Version · 买珠子（困难版）

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1004 To Buy or Not to Buy - Hard Version（35 分） |
| 考点 | DFS + 剪枝、最受约束优先、下界估计 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | 指数级搜索，靠下界与「最受约束颜色」剪枝，N ≤ 100、串长 ≤ 1000 时实测很快 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805155206119424>（1004 To Buy or Not to Buy - Hard Version）
> 时限 400 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Eva would like to make a string of beads with her favorite colors so she went to a small shop to buy some beads. There were many colorful strings of beads. However the owner of the shop would only sell the strings in whole pieces. Hence in some cases Eva might have to buy several strings to get all the beads she needs. With a hundred strings in the shop, Eva needs your help to tell her whether or not she can get all the beads she needs with the least number of extra beads she has to pay for.

For the sake of simplicity, let's use the characters in the ranges [0-9], [a-z], and [A-Z] to represent the colors. In sample 1, buying the 2nd and the last two strings is the best way since there are only 3 extra beads. In sample 2, buying all the three strings won't help since there are three `R` beads missing.

### 输入格式

Each input file contains one test case. Each case first gives in a line the string that Eva wants. Then a positive integer $$N$$ ($$\le 100$$) is given in the next line, followed by $$N$$ lines of strings that belong to the shop. All the strings contain no more than 1000 beads.

### 输出格式

For each test case, print your answer in one line. If the answer is `Yes`, then also output the least number of extra beads Eva has to buy; or if the answer is `No`, then also output the number of beads missing from all the strings. There must be exactly 1 space between the answer and the number.

### 样例

**样例 1**

输入：
```text
RYg5
8
gY5Ybf
8R5
12346789
gRg8h
5Y37
pRgYgbR52
8Y
8g
```

输出：
```text
Yes 3
```

**样例 2**

输入：
```text
YrRR8RRrY
3
ppRGrrYB225
8ppGrrB25
Zd6KrY
```

输出：
```text
No 3
```

## 题意

给定目标珠子串（只要颜色构成，不管顺序），商店有 N 串珠子必须整串买。求买到的珠子能覆盖目标（每种颜色数量都不少于需求）时，最少多买多少颗；若无论如何都凑不齐，输出缺少的颗数。

## 思路

先把目标串统计成每种颜色的需求量。如果所有串合起来都凑不齐，直接输出缺数。

否则是一个「覆盖型」搜索：每一步从当前仍缺的颜色里挑一个**可选串最少**的颜色，枚举「买哪一串来补它」，递归下去。剪枝用三个下界：

1. 已花费 + 仍在缺的颗数（每颗至少多花 1）；
2. 对每种颜色 c，已花费 + 缺数 × 该颜色的「每颗最低单价」（用含 c 的串的长度/含 c 颗数估计）；
3. 最受约束的那个颜色如果一串都买不到，直接回溯。

## 实现要点

* 颜色编号压成 62 个（0-9、a-z、A-Z），每串的计数要按需求截断，避免长串虚增贡献；
* 「最受约束颜色优先」是这题能过的关键，按固定顺序枚举会超时；
* 下界 2 用的是 `unitLB[c] = min over 串(串长 / 该串含 c 的颗数)`，比单纯「缺几颗」强得多；
* 找到更优解时立刻更新全局上界并剪掉代价不小于上界的分支。

## 验证

官方样例 1：目标 RYg5、8 串 → `Yes 3`；样例 2：目标 YrRR8RRrY、3 串 → `No 3`。

## 文件

```
sol.cpp       C++17 题解
sol.c         C11 题解
sol.py        Python 3 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```
