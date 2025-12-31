# L1-097 编程解决一切

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-097 |
| 考点 | 输出 / 入门 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(1) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=1781658570803388416>（L1-097 编程解决一切）
> 时限 400 ms / 内存 65536 KB；本题 5 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

编程解决一切 —— 本题非常简单，就请你直接在屏幕上输出这句话：“Problem? The Solution: Programming.”。

### 输入格式

本题没有输入。

### 输出格式

在一行中输出 `Problem? The Solution: Programming.`。

### 样例

输入：
```text
无
```

输出：
```text
Problem? The Solution: Programming.
```

## 题意

没有输入，输出 `Problem? The Solution: Programming.`。

## 思路

直接输出。

## 实现要点
- 冒号后有空格；
- 句末有句点。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 1 组全部通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（`puts` 常量输出）
sol.py     Python 3 实现（常量输出）
samples/   官方样例 1 组（official1）
```
