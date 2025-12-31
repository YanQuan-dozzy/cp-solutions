# L1-001 Hello World

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-001 |
| 考点 | 输出 / 入门 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(1) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=994805147132084224>（L1-001 Hello World）
> 时限 400 ms / 内存 65536 KB；本题 5 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

这道超级简单的题目没有任何输入。

你只需要在一行中输出著名短句“Hello World!”就可以了。

### 样例

输入：
```text
无
```

输出：
```text
Hello World!
```

## 题意

没有任何输入，只要按题目要求输出一行 `Hello World!`。

## 思路

直接输出固定字符串即可，不需要读入任何数据。

## 实现要点
- 感叹号是英文半角 `!`，不能写成中文全角；
- 行末要有换行符，否则会被判为格式错误。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 1 组全部通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（直接 printf 固定串）
sol.py     Python 3 实现（直接 sys.stdout.write 固定串）
samples/   官方样例 1 组（official1）
```
