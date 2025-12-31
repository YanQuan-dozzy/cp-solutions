# 1008 Airline Routes · 航线往返查询

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1008 Airline Routes（35 分） |
| 考点 | 强连通分量、Tarjan、迭代写法 |
| 代码 | `sol.cpp`（迭代 Tarjan，C++17）/ `sol.c`（C11，前向星）/ `sol.py`（Python 3）、`brute.cpp`（每查询双向 BFS）、`gen.cpp`（数据生成） |
| 复杂度 | O(N + M + K) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805153478066176>（1008 Airline Routes）
> 时限 400 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given a map of airline routes, you are supposed to check if a round trip can be planned between any pair of cities.

### 输入格式

Each input file contains one test case. For each case, the first line gives two positive integers N (2≤ N ≤ 10⁴) and M (≤ 6N), which are the total number of cities (hence the cities are numbered from 1 to N) and the number of airline routes, respectively. Then M lines follow, each gives the information of a route in the format of the source city index first, and then the destination city index, separated by a space. It is guaranteed that the source is never the same as the destination.

After the map information, another positive integer K is given, which is the number of queries. Then K lines of queries follow, each contains a pair of distinct cities' indices.

### 输出格式

For each query, output in a line `Yes` if a round trip is possible, or `No` if not.

### 样例

输入：
```text
12 19
3 4
1 3
12 11
5 9
6 2
3 2
10 7
9 1
7 12
2 4
9 5
2 6
12 4
11 10
4 8
8 12
11 8
12 7
1 5
20
11 4
12 7
3 6
2 3
5 3
3 9
4 3
8 3
8 10
10 11
7 8
7 1
9 5
1 9
2 6
3 1
3 12
7 3
6 9
6 8
```

输出：
```text
Yes
Yes
No
No
No
No
No
No
Yes
Yes
Yes
No
Yes
Yes
Yes
No
No
No
No
No
```

## 题意

有 N 座城市、M 条**单向**航线。K 次询问，每次给出 A、B，问是否存在一条从 A 到 B
的路线，以及一条从 B 回 A 的路线（两条路线可以不同）。

输出 `Yes` / `No`。

## 思路

A 能到 B 且 B 能到 A ⟺ **A、B 在同一个强连通分量（SCC）里**。

用 Tarjan 求 SCC，之后每个询问 O(1) 比较分量编号。

实现上用**迭代版 Tarjan**（显式栈 + 每个结点"下一条待扩展的边"下标），
避免 N 很大时递归爆栈。求完 SCC 后把所有答案拼进一个字符串一次输出，
减少 I/O 次数。

## 实现要点

* Windows 下程序输出是 CRLF，和 Linux 参考输出 `diff` 前要先 `tr -d '\r'`，
  否则会看到"每一行都不同"的假错误。

## 验证

* 官方样例 20 个询问全部正确；
* 500 组随机小图与"每查询两次 BFS"的暴力对拍零失败；
* N = 1e4、M = 6N、K = 1e4 的极限数据 62 ms，且输出与暴力在极限数据上一致。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致，另与 `brute.cpp` 在 30 组随机小图上对拍零失败。

## 文件

```
sol.cpp      迭代 Tarjan + O(1) 询问
sol.c        C11 实现（前向星 + 迭代 Tarjan）
sol.py       Python 3 实现（迭代 Tarjan + O(1) 询问）
brute.cpp    暴力（每查询两次 BFS）
gen.cpp      随机小图 / 1e4 大环极限数据生成器
samples/official1.in / .out   官方样例（12 城 19 边，20 次询问）
```
