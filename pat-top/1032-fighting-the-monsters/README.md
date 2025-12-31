# 1032 Fighting the Monsters · 打怪占领所有基地

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1032 Fighting the Monsters（35 分） |
| 考点 | 最小生成树、拟阵贪心、双目标 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(M log M + M α(N))，N, M ≤ 10⁴ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1621700616307433472>（1032 Fighting the Monsters）
> 时限 200 ms / 内存 65536 KB；本题 35 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

![dgsj.JPG](~/004493ac-7061-48f0-a16f-7219a8bb3fc0.JPG)

Many computer games are designed to attract players to gain achievements and badges through a series of battles. They must defeat the monster to reach their goal.

Now given $$N$$ bases in a map, a player is supposed to conquer all the bases and gain the badges one by one through the paths in the map, while each path is guarded by a monster.  Each monster has its own power and carries its own weapon.  The amount of energy taken to defeat a monster is the same as that of the monster's power.  Each weapon also has a power level.  When a monster is defeated, its weapon will be seized by the player.

Your job is to find a way to help the player conquer all the bases with minimum lose of energy.  If such a solution is not unique, you must find the one to seize maximum amount of weapon powers, which is guaranteed to be unique.

### 输入格式

Each input file contains one test case. For each case, the first line gives two positive integers $$N$$ and $$M$$ (both no more than $$10^4$$), being the total numbers of bases and monsters, respectively. Then $$M$$ lines follow, where the $$i$$-th line ($$i=1, \cdots , M$$) describes the $$i$$-th monster's information in the following format:

```
B1 B2 Power Weapon
```
where `B1` and `B2` are the indices (from 0 to $$N-1$$) of the two bases; `Power` and `Weapon` are both positive integers no more than $$10^4$$, corresponding to the power levels of the monster and its weapen.  It is guaranteed that at most one path (and hence one monster) is connecting each pair of different bases.

### 输出格式

Print in the first line the minimum lose of energy in order to conquer all the bases, and the maximum amount of weapon powers one can seize in a solution.  Then in the next line, print all the monsters to be defeated in ascending order of their indices.  All the numbers in a line must be separated by one space, and there must be no extra space at the beginning or the end of the line.

### 样例

输入：
```text
6 9
4 3 32 3
1 5 43 5
1 0 32 3
0 2 28 8
4 2 19 1
2 3 28 10
0 4 28 2
1 2 28 3
3 1 19 1
```

输出：
```text
137 25
2 4 5 6 9
```

## 题意

N 个基地之间有 M 条通路，每条通路有一只怪物（战力 Power）和一件武器（威力 Weapon）。要打通所有基地，先要求总消耗战力最小，再要求缴获的武器总威力最大。输出最小总战力、最大武器总威力，以及要打的怪物编号（升序）。

## 思路

「让所有基地连通、总战力最小」就是**最小生成树**。第二个目标是在所有 MST 中选武器总威力最大的那棵——生成树构成**拟阵**，把边按 `(Power 升序, Weapon 降序)` 排序后做 Kruskal，得到的就是「先最小化战力、再最大化武器」的最优解。

## 实现要点

* 排序的次关键字必须是 Weapon **降序**；
* 输出的是怪物编号（输入行号，从 1 开始）升序；
* 同战力同武器时按编号排，保证确定性；
* 总战力、总威力用 `long long`。

## 验证

官方样例 → `137 25`，怪物列表 `2 4 5 6 9`（与官方输出一致）。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.006 s / 0.9 MB，提交号 `2127593966071873536`。
