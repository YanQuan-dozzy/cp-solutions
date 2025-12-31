# L3-002 特殊堆栈

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L3-002 |
| 考点 | 栈、树状数组求第 k 小 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(log V) 每次操作，V = 10^5 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=994805053695574016>（L3-002 特殊堆栈）
> 时限 400 ms / 内存 65536 KB；本题 30 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

堆栈是一种经典的后进先出的线性结构，相关的操作主要有“入栈”（在堆栈顶插入一个元素）和“出栈”（将栈顶元素返回并从堆栈中删除）。本题要求你实现另一个附加的操作：“取中值”——即返回所有堆栈中元素键值的中值。给定 N 个元素，如果 N 是偶数，则中值定义为第 N/2 小元；若是奇数，则为第 (N+1)/2 小元。

### 输入格式

输入的第一行是正整数 N（≤ 10⁵）。随后 N 行，每行给出一句指令，为以下 3 种之一：

```
Push key
Pop
PeekMedian
```


其中 `key` 是不超过 10⁵ 的正整数；`Push` 表示“入栈”；`Pop` 表示“出栈”；`PeekMedian` 表示“取中值”。

### 输出格式

对每个 `Push` 操作，将 `key` 插入堆栈，无需输出；对每个 `Pop` 或 `PeekMedian` 操作，在一行中输出相应的返回值。若操作非法，则对应输出 `Invalid`。

### 样例

输入：
```text
17
Pop
PeekMedian
Push 3
PeekMedian
Push 2
PeekMedian
Push 1
PeekMedian
Pop
Pop
Push 5
Push 4
PeekMedian
Pop
Pop
Pop
Pop
```

输出：
```text
Invalid
Invalid
3
2
2
1
2
4
4
5
3
Invalid
```

## 题意

实现栈的 `Push key`、`Pop`、`PeekMedian`。中值定义：

* N 为偶数取第 `N/2` 小；
* N 为奇数取第 `(N+1)/2` 小。

即第 `(N+1)/2` 小（下取整）。非法操作（空栈 `Pop` 或 `PeekMedian`）输出 `Invalid`。

## 思路

* 用普通数组维护栈；
* 用树状数组（下标为 key，值域 ≤ 10^5）维护当前栈内元素的多重集；
* `PeekMedian` 在树状数组上二分出第 `(size+1)/2` 小。

## 实现要点

* 树状数组上倍增找第 k 小，O(log V)；
* `Push` 与 `Pop` 同时更新栈和树状数组。

## 验证

* 官方样例通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解
sol.c      C11 实现（手写树状数组求第 k 小）
sol.py     Python 3 实现（树状数组 + 快速 IO）
samples/   官方样例 1 组（official1）；自测样例 1 组（sample1）
```
