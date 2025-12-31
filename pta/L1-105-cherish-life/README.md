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

> **说明**：官方练习集中本题题面为模板占位（「请在这里写题目描述」），给出的样例也是模板残留，与实际评测数据无关。以下内容依据本人在 PTA 的 AC 提交还原。

本题是一道签到题，没有有效输入，要求原样输出下面这句话：

```text
Always code as if the guy who ends up maintaining your code will be a violent psychopath who knows where you live.
```

## 题意

官方题面在练习集里是模板占位，实际是一道签到题：没有有效输入，直接输出那句关于「维护你代码的人是个暴力精神病」的名言。

## 思路

原样输出固定字符串即可。

## 实现要点
- 这句话很长，注意 `psychopath`、`violent` 等单词的拼写；
- 练习集给出的输入输出样例是模板残留，与本题无关。

## 验证

官方题面未提供样例，本地仅验证编译通过（g++ -O2 -std=c++17）。

自测样例 5 组（自造，`samples/sample1…5`）在三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（`puts` 常量输出）
sol.py     Python 3 实现（常量输出）
samples/   自测样例 5 组（自造，sample1…5）.in/.out
```
