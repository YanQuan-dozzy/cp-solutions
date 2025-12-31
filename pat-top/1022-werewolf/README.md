# 1022 Werewolf · 狼人杀（M 狼 L 说谎者）

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1022 Werewolf（35 分） |
| 考点 | 子集和 DP、bitset、字典序贪心重构 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(N·M·(N·M)/64) 的 bitset 递推 + 回溯重构，N ≤ 100 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805149279567872>（1022 Werewolf）
> 时限 100 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Werewolf（狼人杀） is a game in which the players are partitioned into two parties: the werewolves and the human beings. Suppose that in a game,

- player #1 said: "Player #2 is a werewolf.";
- player #2 said: "Player #3 is a human.";
- player #3 said: "Player #4 is a werewolf.";
- player #4 said: "Player #5 is a human."; and
- player #5 said: "Player #4 is a human.".

Given that there were 2 werewolves among them, at least one but not all the werewolves were lying, and there were exactly 2 liars. Can you point out the werewolves?

Now you are asked to solve a harder vertion of this problem: given that there were N players, with M werewolves among them, at least one but not all the werewolves were lying, and there were exactly L liars. You are supposed to point out the werewolves.

### 输入格式

Each input file contains one test case. For each case, the first line gives three positive integer N (5 $$\le$$ N $$\le$$ 100), M and L (2 $$\le$$ M，L $$<$$ N). Then N lines follow and the i-th line gives the statement of the i-th player (1 $$\le$$ i $$\le$$ N), which is represented by the index of the player with a positive sign for a human and a negative sign for a werewolf.

### 输出格式

If a solution exists, print in a line in descending order the indices of the M werewolves. The numbers must be separated by exactly one space with no extra spaces at the beginning or the end of the line. If there are more than one solution, you must output the largest solution sequence -- that is, for two sequences A = { a[1], ..., a[M] } and B = { b[1], ..., b[M] }, if there exists 0 $$\le$$ k $$<$$ M such that a[i] = b[i] (i $$\le$$ k) and a[k+1]$$>$$b[k+1], then A is said to be larger than B. In case there is no solution, simply print `No Solution`.

### 样例

**样例 1**

输入：
```text
5 2 2
-2
+3
-4
+5
+4
```

输出：
```text
4 1
```

**样例 2**

输入：
```text
6 2 3
-2
+3
-4
+5
+4
-3
```

输出：
```text
6 4
```

**样例 3**

输入：
```text
6 2 5
-2
+3
-4
+5
+4
+6
```

输出：
```text
No Solution
```

## 题意

N 个玩家，其中恰有 M 个狼人。每人说一句话 `±j`：正号表示「j 是好人」，负号表示「j 是狼人」。已知恰好有 L 个人说谎，且狼人里**至少一个说谎、至少一个没说谎**。求字典序最大的狼人集合（按降序排列输出），无解输出 `No Solution`。

## 思路

把「说谎人数」写成狼人集合的函数。对每个玩家 v 记 `a_v` = 指认「v 是好人」的句子数、`b_v` = 指认「v 是狼人」的句子数。若 v 是好人，指认它是狼的 b_v 句都是假话；若 v 是狼，指认它是好人的 a_v 句都是假话。于是

> 总假话数 = B + Σ_{v∈W} (a_v − b_v)，其中 B = Σ b_v。

问题变成：选 M 个玩家，使 `Σ c_v = L − B`（c_v = a_v − b_v）。用 bitset 做「选 k 个、和为 s」的可行性 DP（s 平移偏移量），然后**从大到小贪心**：能选就选，用 DP 表判断剩余是否可行，得到的就是字典序最大的解。

最后再验证「狼人里至少一个说谎、至少一个没说谎」（这一步依赖题目给定集合，直接检查即可；若贪心解不满足就继续回溯下一种方案）。

## 实现要点

* 把「假话数」化成狼人集合的线性函数是本题的关键一步，否则只能指数枚举；
* c_v 可能是负数，bitset 的下标要用偏移量平移；
* 字典序最大 = 从编号大的玩家开始贪心，可行性用 DP 表 O(1) 查询；
* 输出要按编号降序、空格分隔、行尾无多余空格；
* 「至少一个狼说谎、至少一个没说谎」是额外约束，必须显式校验。

## 验证

三个官方样例：`5 2 2 → 4 1`、`6 2 3 → 6 4`、`6 2 5 → No Solution`；另外与暴力枚举 C(N,M) 在 300 组随机小数据上逐一对拍一致。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
samples/official3.in / .out   官方样例 3
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.028 s / 24.8 MB，提交号 `2127593487820591104`。
