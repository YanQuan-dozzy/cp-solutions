# 1012 Greedy Snake · 贪吃蛇（剩果最少）

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1012 Greedy Snake（35 分） |
| 考点 | 状态记忆化搜索、位掩码、枚举加障碍 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | 每个起点一次记忆化搜索，状态 = (蛇头, 蛇身掩码)；N ≤ 15，实测 N=15 全图约 0.7 s |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805152010059776>（1012 Greedy Snake）
> 时限 1000 ms / 内存 65536 KB；本题 35 分，作者 LIU, Rujia
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Have you ever played the game "Greedy Snake"? In the game, we control the movements of the snake to eat the fruits scattered in the game field, while the snake's body gets longer whenever it eats a fruit. The goal of the game is to make the snake eat as many fruits as possible, before its head has no where to go. It would be a real challenge to let you program this game, right now.

![greedysnake.jpg](~/4cca423d-2fb5-4071-9a0a-e675297f4114.jpg)

But hey! Relax! This time you are only asked to program a simplified version of the game. In this simple version, the fruits are all over the place except at some extra obstacle cells. The snake's body will extend all the way along the path while it eats the fruits. You may take any fruit cell as the starting position of the snake. Then you have four directions to choose from: UP, DOWN, LEFT or RIGHT. Once you pick up a direction for the snake, it must keep going until it hits an obstacle or its own body. This procedure repeats until the head of the snake has no where to go -- that is, every adjacent cell of its head is either an obstacle or its own body. Your task is to minimize the number of fruits left.

For example, let's define the game field to be a 6 by 6 maze, surrounded by obstacle cells `#`, with one extra obstacle `@`. `S` is the starting position of the snake. All the fruits are represented by dots.

```
######
#..S@#
#....#
#....#
#....#
######
```
Then if you decide to move DOWN, RIGHT, and UP, the results are shown below.

```
######
#..*@#
#..*.#
#..*.#
#..S.#
######
```
```
######
#..*@#
#..*.#
#..*.#
#..*S#
######
```
```
######
#..*@#
#..*S#
#..**#
#..**#
######
```

Now the snake is stucked, the game is over, and there are 8 fruits left. However, by carefully changing your moves or choosing another starting position, you can actually control the snake to eat up all the fruits. Try it out!

Task 1: minimize the number of fruits left, and count the number of starting positions that can lead to the optimal solution.

Task 2: To make things more interesting, you may replace one fruit cell by an obstacle, to obtain a better result, and count the number of ways to add an obstacle that leads to the better result. In case there is no way to improve the result by adding one obstacle, you should point out this situation.

### 输入格式

Each input file contains one test case. For each case, the first line contains two integers $$N$$ ($$4 \le N \le 15$$), the size of the game field, and $$K$$ ($$0 \le K \le 2$$), the number of extra obstacles. Then $$K$$ lines follow, each gives the coordinates of an obstacle in the format "$$x_i$$ $$y_i$$" where $$2 \le x_i, y_i \le N-1$$.

### 输出格式

For each case, print the results in two lines. In the first line print the minimal number of fruits left, and the number of different optimal starting positions. Then in the second line, either print $$-1$$ if there is no way to improve the result, or two integers: the better result and the number of optimal ways to add an obstacle.

### 样例

**样例 1**

输入：
```text
6 1
2 5
```

输出：
```text
0 4
-1
```

**样例 2**

输入：
```text
6 2
2 2
3 3
```

输出：
```text
2 1
0 2
```

## 题意

N×N 的地图（四周是障碍），另有 K（≤2）个附加障碍，其余格子都是果子。蛇可以从**任意果子格**出发，每次选一个方向一直滑到撞上障碍或自己的身体，沿路吃光所有果子，直到四个方向都走不了为止。

先求「最少剩几个果子」以及能达到这个结果的起点个数；再允许**额外放一个障碍**，如果能让剩果更少，输出新的最少剩果数和最优放法的个数，否则输出 −1。

## 思路

蛇身就是它走过的格子集合，蛇头也包含在内，所以一个局面可以用「蛇头 + 蛇身位掩码（N² ≤ 225 位）」完整表示。对每个起点做**记忆化搜索**：枚举四个方向 → 沿路把经过的格子并入蛇身（顺便数吃到的果子）→ 递归；四个方向都动不了就是终局，剩果数 = 总果数 − 吃到数。取最大值即为该起点的最优。

注意 memo 必须按 **(蛇头, 蛇身)** 建键：同一组蛇身格子的不同行走顺序会得到不同的蛇头，只按蛇身记忆会算错。

第二部分直接枚举「把障碍加在哪个果子格上」，每次重跑一遍全部起点的搜索，取改进后的最优值。

## 实现要点

* memo 键要包含蛇头，否则同蛇身不同头的状态被错误合并（这是最容易踩的坑）；
* 蛇身用 225 位的四个 `uint64` 位掩码表示，哈希表按头分桶；
* 滑动时「撞到障碍或自己身体」才停，停在最后一个合法格子；
* 加障碍时总果数要 −1（被压住的果子不算了），枚举完要还原；
* 第二问要输出「最优放法的个数」，不是起点的个数。

## 验证

官方样例 1：`6 1 / 2 5` → `0 4` 与 `-1`；样例 2：`6 2 / 2 2`、`3 3` → `2 1` 与 `0 2`。N=15 数据约 0.7 s 出解。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.550 s / 2.6 MB，提交号 `2127596256176095232`。
