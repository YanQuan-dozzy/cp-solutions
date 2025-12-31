# L1-014 简单题

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-014 |
| 考点 | 输出 / 入门 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(1) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=994805125929877504>（L1-014 简单题）
> 时限 400 ms / 内存 65536 KB；本题 5 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

这次真的没骗你 —— 这道超级简单的题目没有任何输入。

你只需要在一行中输出事实：`This is a simple problem.` 就可以了。

### 样例

输入：
```text
无
```

输出：
```text
This is a simple problem.
```

## 题意

没有输入，输出固定一句话 `This is a simple problem.`。

## 思路

直接输出即可。

## 实现要点
- 整句含三个空格和句末英文句点，逐字符比对不要漏；
- 行末补换行更稳妥。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 1 组全部通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（直接 printf 固定串）
sol.py     Python 3 实现（直接 write 固定串）
samples/   官方样例 1 组（official1）
```
