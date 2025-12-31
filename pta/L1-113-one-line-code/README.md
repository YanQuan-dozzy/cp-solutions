# L1-113 一行代码

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-113 |
| 考点 | 输出 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(1) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=2045820921833533440>（L1-113 一行代码）
> 时限 400 ms / 内存 65536 KB；本题 5 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

每次一行代码，建起我们的未来 —— 本题非常简单，就请你直接在屏幕上输出这句话：“Building the Future, One Line of Code at a Time.”。

### 输入格式

本题没有输入。

### 输出格式

在一行中输出 `Building the Future, One Line of Code at a Time.`。

### 样例

输入：
```text
无
```

输出：
```text
Building the Future, One Line of Code at a Time.
```

## 题意

无输入，输出一句话：`Building the Future, One Line of Code at a Time.`

## 思路

直接输出即可，注意大小写、逗号、句点与原句完全一致。

## 实现要点

- 本题无输入，直接输出常量串 `Building the Future, One Line of Code at a Time.`。
- 逐字符对齐：每个单词首字母大写，`Time.` 后面有句点。
- 结尾换行。

## 验证

样例输出一致。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解
sol.c      C11 实现（`puts` 常量输出）
sol.py     Python 3 实现（常量输出）
samples/   官方样例 1 组（official1）；自测样例 1 组（sample1）
```
