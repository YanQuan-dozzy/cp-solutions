# 1031 Path to Infinity · 凑出目标表达式

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1031 Path to Infinity（35 分） |
| 考点 | 全排列搜索、ASCII 字典序、贪心枚举顺序 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | 搜索所有「数字多重排列 × 运算符多重排列」，n ≤ 10，靠剪枝加速 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1478636592323768320>（1031 Path to Infinity）
> 时限 2000 ms / 内存 65536 KB；本题 35 分，作者 W. Caizhi; D. Longao
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

*Path to Infinity* is a never-ending math mini-game in the RPG Secrets of Grindea. In this mini-game, players are faced with a set of $$n$$ pressure plates marked with digits from 0 to 9, another set of $$(n-1)$$ pressure plates marked with operators '+' (addition), '-' (subtraction) or '\*' (multiplication) and a target number $$m$$ shown in the flame of the green torch on the right. To proceed through this level, players have to step on the pressure plates in the correct order to form an expression whose value is exactly the same with the target number. All the pressure plates must be used exactly once.

![sog.png](~/f75b3fca-784b-4047-8c8d-2cf82ba8a064.png)

Note that in this mini-game, all the operators have the same priority and expression is calculated from left to right. For example, expression $$1 + 2 * 2$$ will be figured out as $$6$$, not $$5$$.

You are now presented with one level of such mini-game. How many different expressions can you build from the given digits and operators so that the value of the expression is exactly $$m$$?

Two expressions are considered different if there exists an integer $$i$$ such that $$1 \le i \le n$$ and the $$i$$-th operand in the two expressions are different, or if there exists an integer $$j$$ such that $$1 \le j < n$$ and the $$j$$-th operator in the two expressions are different.

### 输入格式

There is only one test case. The first line of the input contains two integers $$n$$ and $$m$$ ($$2 \le n \le 10$$, $$-10^9 \le m \le 10^9$$), indicating the number of digit pressure plates and the target number.

The second line of the input contains two strings $$s$$ and $$t$$ ($$|s| = n$$, $$|t| = n - 1$$) separated by a space. String $$s$$ will only contain digits from 0 to 9, where the $$i$$-th digit represents the digit marked on the $$i$$-th digit pressure plate. String $$t$$ will only contain operators '+', '-' and '\*', where the $$i$$-th operator represents the operator marked on the $$i$$-th operator pressure plate.

### 输出格式

Output two lines. The first line contains an integer indicating the number of different expressions built from the given digits and operators so that its value is exactly $$m$$. The second line contains a string without spaces indicating the desired expression with the smallest lexicographic order. Characters in the expressions are compared by their ASCII code.

If one cannot build any desired expression, print "Impossible" on the second line instead.

### 样例

**样例 1**

输入：
```text
10 12
3321001233 +++---***
```

输出：
```text
424007
0*0*1+2+2+3-1*3-3-3
```

**样例 2**

输入：
```text
3 2
111 **
```

输出：
```text
0
Impossible
```

## 题意

有 n 个数字牌（0-9，可能重复）和 n−1 个运算符牌（`+ - *`，可能重复），全部用且只用一次，按「左到右、同一优先级」求值（所以 `1+2*2 = 6`）。问有多少种表达式等于 m，并输出**字典序最小**的那个表达式。

## 思路

把表达式的字符位置依次填满：位置 0、2、4… 填数字，位置 1、3、5… 填运算符。由于求值是从左到右的折叠，不需要建表达式树，边填边算当前值即可（填数字时才真正执行前一个运算符）。

枚举顺序按 ASCII 升序：数字位 `0..9`，运算符位 `*`(42) < `+`(43) < `-`(45)。因为字典序比较是从左往右逐字符比，**第一个走通的完整表达式就是字典序最小的**，之后只要继续数完全部的解。

剪枝：如果 0 已经用完（乘 0 清零的效果消失），那么剩下的步骤里 `|v|` 最多每步缩小 9、最多每步放大到 `9|v|+9`，据此可以提前砍掉「拉不回来」和「涨不上去」的分支。

## 实现要点

* 运算符 ASCII 顺序是 `*` < `+` < `-`，枚举顺序影响「输出字典序最小」的正确性；
* 同一个数字/运算符重复出现时按**多重集**枚举（用计数数组），否则同样的表达式会被重复计数；
* 剪枝只在 0 用完时才成立——还有 0 就随时可能清零，不能按大小剪；
* 求值必须严格「从左到右」，不能按普通优先级。

## 验证

官方样例 1：`10 12 / 3321001233 +++---***` → `424007` 与表达式 `0*0*1+2+2+3-1*3-3-3`（与官方答案逐字符一致）；样例 2：`3 2 / 111 **` → `0 / Impossible`。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**2/35，超时**（限时 2000 ms，本解在 n = 10 的强数据上搜索量过大），提交号 `2127596603295043584`。
