# L1-038 新世界

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-038 |
| 考点 | 输出 / 入门 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(1) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=994805093038145536>（L1-038 新世界）
> 时限 400 ms / 内存 65536 KB；本题 5 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

这道超级简单的题目没有任何输入。

你只需要在第一行中输出程序员钦定名言“Hello World”，并且在第二行中输出更新版的“Hello New World”就可以了。

### 样例

输入：
```text
无
```

输出：
```text
Hello World
Hello New World
```

## 题意

没有输入，第一行输出 `Hello World`，第二行输出 `Hello New World`。

## 思路

直接输出两行。

## 实现要点
- 两行都要换行结尾；
- 注意 `New` 首字母大写。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 1 组全部通过。三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（无输入，一次 printf 输出两行）
sol.py     Python 3 实现（无输入，一次 write 输出两行）
samples/   官方样例 1 组（official1）
```
