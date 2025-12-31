# 1031 Path to Infinity · 凑出目标表达式

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1031 Path to Infinity（35 分） |
| 考点 | 反向 DP（从目标值倒推）、状态压缩、大计数、字典序贪心重构 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | 状态数 2ⁿ × (c₊+1)(c₋+1)(c\*+1) ≤ 6.5 万，每个状态存「能到目标的值 → 方案数」；n = 10 的极端数据 0.1 s 量级 |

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

**为什么不能直接搜。** 求值是 `v ← v op d` 的左到右折叠，所以正向状态是「剩余板子 + 当前值」。这个方向的长尾极长：n = 10、数字全不同、`+ - *` 各 3 个时，光是「能凑到 12」的表达式就有两千多万个，状态表会膨胀到千万级，2 s 内做不完。

**反过来算。** 对每个「已用板子」状态，记 `f(v)` 为「用剩下的板子从 v 出发，能凑出目标 m 的方案数」，则

```
f_state(v) = Σ_{op, d}  f_next( apply(v, op, d) )
```

`apply` 对 v 是**双射**，所以可以从 next 的「哪些值能到目标」反推出 v：

| 运算符 | 由 w 反推 v |
| --- | --- |
| `+` | `v = w - d` |
| `-` | `v = w + d` |
| `*` | `v = w / d`（要整除） |

这样反向递推里只会出现「真的能到目标」的值，规模比正向小两个数量级：极端数据下总共只有约 12 万个 (状态, 值) 项。

**唯一麻烦：`* 0`。** 只要状态里同时还有数字 0 和乘号，任何 v 都会变成 0，反解出来的 v 有**无穷多个**。于是把每个状态拆成两部分：

* `U`：对所有 v 都成立的方案数（来自「某一步乘了 0」的分支）；
* `F`：有限的 `值 → 方案数` 表。

父状态做反解时，`U` 整体上移（反解「所有 w」仍是「所有 v」），`F` 按上表平移。

**计数口径。** 把每块板子当**标签不同**来计数（相同数字的不同板子算不同），最后除以 `∏(重复数字个数的阶乘)` 即为「不同表达式」数。标签计数最大 `10! · 9!/(3!3!3!) ≈ 6.1e9`，`long long` 足够。

**字典序最小。** 从前往后逐位贪心：每一位按 ASCII 升序试（数字 `0..9`，运算符 `*`(42) < `+`(43) < `-`(45)），用上面的 `f` 判断「选了它之后还有没有解」，第一个能走通的字符就是这一位。运算符位要先于数字位定，因为字典序比较时运算符在前。

## 实现要点

* 状态编码为 `(mask, p, m, q)`：mask 是已用掉的数字板，p/m/q 是已用的 `+`/`-`/`*` 个数，恒有 `popcount(mask) = p+m+q+1`；
* `* 0` 的「无限反解」必须做成 `U` 分量：漏掉会少算，直接往表里塞会爆；
* 第一个数字没有前置运算符，起点要单独枚举一遍；
* 计数先按标签算、最后整除 `∏c!`，比边搜边去重干净得多。

## 验证

官方样例 1：`10 12 / 3321001233 +++---***` → `424007` 与 `0*0*1+2+2+3-1*3-3-3`（逐字符一致）；样例 2：`3 2 / 111 **` → `0 / Impossible`。
另外与暴力（n ≤ 6，枚举全部数字排列 × 运算符排列，同时取字典序最小）对拍 200 组随机数据，个数、最小表达式、表达式求值全部一致；`n = 10` 全不同数字 + `+++---***` 的极端数据约 0.11 s 出解。

## 文件

```
sol.cpp       C++17 题解
sol.c         C11 题解
sol.py        Python 3 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```
