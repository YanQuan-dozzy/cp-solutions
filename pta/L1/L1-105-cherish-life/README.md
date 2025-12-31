# L1-105 珍惜生命

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-105 |
| 考点 | 输出 / 入门 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(1) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=1913922872972247040>（L1-105 珍惜生命）
> 时限 400 ms / 内存 65536 KB；本题 5 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

前辈工程师 Martin Golding 教育我们说：“Always code as if the guy who ends up maintaining your code will be a violent psychopath who knows where you live.”（写代码的时候，总是要把维护你代码的那个家伙想象成一个有暴力倾向的精神病，他还知道你住哪儿）。本题就请你直接在屏幕上输出这句话。

### 输入格式

本题没有输入。

### 输出格式

在一行中输出 `Always code as if the guy who ends up maintaining your code will be a violent psychopath who knows where you live.`。

### 样例

输入：
```text
无
```

输出：
```text
Always code as if the guy who ends up maintaining your code will be a violent psychopath who knows where you live.
```

## 题意

签到题：没有有效输入，把上面那句名言原样输出。

## 思路

直接输出固定字符串，不需要读入任何数据。

## 实现要点
- 这句话很长，注意 `psychopath`、`violent`、`maintaining` 等单词的拼写；
- 句末的英文句号是这句名言的一部分，不能漏；
- 行末要有换行符。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 1 组通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例与 5 组自测样例上输出逐字节一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（`puts` 常量输出）
sol.py     Python 3 实现（常量输出）
samples/   官方样例 1 组（official1）+ 自测样例 5 组（自造，sample1…5）
```
