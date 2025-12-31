# 1024 Currency Exchange Centers · 货币兑换中心（MST + 中心数最少）

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1024 Currency Exchange Centers（35 分） |
| 考点 | 最小生成树、Kruskal、等权分组的二次目标 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(M log M + M α(N))，N, M ≤ 10⁴ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1038430372098768896>（1024 Currency Exchange Centers）
> 时限 250 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

There are currently 168 internationally recognized unique national currencies in this world.  But let us assume that we have business with other species in the  entire universe...  To change one currency to another, we need currency exchange centers, and they charge fees for it.  Now given a list of informations of these centers, you are supposed to find a collection of the centers so that we can make change between any two currencies (directly or indirectly) through them.  Since such a kind of collection may not be unique, you must find the one with the minimum total fees; and if there are still more than one solution, find the one with the minimum number of centers -- it is guaranteed that such a solution is unique.

### 输入格式

Each input file contains one test case. For each case, the first line gives two positive integers $$N$$ and $$M$$ (both no more than $$10^4$$), being the total numbers of currencies and the size of the list of currency exchange center informations, respectively. Then $$M$$ lines follow, each describes a piece of information in the following format:

```
C1 C2 Center Fee
```
where `C1` and `C2` are the indices (from 0 to $$N-1$$) of the two currencies; `Center` is a string of 3 capital English letters representing the name of a center; and `Fee` is a positive integer no more than $$10^4$$.  It is guaranteed that at most one exchange center is given for each pair of different currencies.

### 输出格式

Print in the first line the total number of currency exchange centered being collected, and the total amount of fees they charge, separated by a space.  Then in the following lines, print the centers which must be collected in the same format as the input.  The centers must be output in alphabetical order of their names, and if there is a tie, in ascending order of their fees.  It is guaranteed that such a solution exists and is unique.

### 样例

输入：
```text
6 9
4 3 CBC 32
1 5 HSB 43
1 0 HSB 32
0 2 CTB 28
4 2 CBC 19
2 3 CBC 28
0 4 ABC 28
1 2 ABC 32
3 1 CTB 19
```

输出：
```text
3 137
4 2 CBC 19
2 3 CBC 28
3 1 CTB 19
0 2 CTB 28
1 5 HSB 43
```

## 题意

N 种货币，M 条「兑换中心」信息，每条 `C1 C2 Center Fee` 表示某个中心可以在两种货币间兑换、收费 Fee。选一批中心，使任意两种货币都能（直接或间接）兑换，先最小化总费用，再最小化中心的**个数**。输出中心数、总费用，以及被选中的那些边（按中心名字典序、同中心按费用升序）。

## 思路

总费用最小的连通子图就是**最小生成树**（费用即边权），所以先按费用做 Kruskal。

第二个目标「中心数最少」：把边按费用分组，**同费用的同一层内**先尝试用「已经出现过的中心」的边，再考虑引入新中心。因为费用相同的边可以互换而不影响总费用，优先复用老中心就能把中心数压到最小。

最后把选中的边按 `(中心名, 费用)` 排序输出。

## 实现要点

* 输出的是**被选中的边**（MST 的边），不是中心的所有边；
* 同一个中心可以出现在多条边里，统计中心数要按名字去重；
* 等费用分组的「先复用、后新开」是这题的第二个关键；
* 节点下标从 0 开始，输出沿用输入的端点顺序。

## 验证

官方样例 → `3 137`，随后 5 行兑换边与官方输出逐字一致。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.013 s / 2.0 MB，提交号 `2127593547817545728`。
