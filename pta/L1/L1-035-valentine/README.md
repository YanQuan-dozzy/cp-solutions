# L1-035 情人节

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-035 |
| 考点 | 字符串 / 输入处理 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(人数) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=994805097018540032>（L1-035 情人节）
> 时限 400 ms / 内存 65536 KB；本题 15 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

![](~/356)

以上是朋友圈中一奇葩贴：“2月14情人节了，我决定造福大家。第2个赞和第14个赞的，我介绍你俩认识…………咱三吃饭…你俩请…”。现给出此贴下点赞的朋友名单，请你找出那两位要请客的倒霉蛋。

### 输入格式

输入按照点赞的先后顺序给出不知道多少个点赞的人名，每个人名占一行，为不超过10个英文字母的非空单词，以回车结束。一个英文句点`.`标志输入的结束，这个符号不算在点赞名单里。

### 输出格式

根据点赞情况在一行中输出结论：若存在第2个人A和第14个人B，则输出“A and B are inviting you to dinner...”；若只有A没有B，则输出“A is the only one for you...”；若连A都没有，则输出“Momo... No one is for you ...”。

### 样例

输入（样例 1）：
```text
GaoXZh
Magi
Einst
Quark
LaoLao
FatMouse
ZhaShen
fantacy
latesum
SenSen
QuanQuan
whatever
whenever
Potaty
hahaha
.
```

输出（样例 1）：
```text
Magi and Potaty are inviting you to dinner...
```

输入（样例 2）：
```text
LaoLao
FatMouse
whoever
.
```

输出（样例 2）：
```text
FatMouse is the only one for you...
```

输入（样例 3）：
```text
LaoLao
.
```

输出（样例 3）：
```text
Momo... No one is for you ...
```

## 题意

按点赞顺序读入人名，读到 `.` 结束；若至少有 14 人则输出第 2 人和第 14 人，只有 2~13 人则输出第 2 人，不足 2 人则输出固定提示。

## 思路

循环读入名字并计数，读到 `.` 就停止；根据已读人数分三种情况拼接输出句子。

## 实现要点
- `.` 只表示结束，不计入人数；
- 三种情况的英文句子必须逐字一致，包括省略号和空格；
- 只需要前 14 个名字，多读无益。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 3 组全部通过。三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 3 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（名字表放全局，读到 `.` 即停）
sol.py     Python 3 实现（按 token 切分，同样最多读 14 个）
samples/   官方样例 3 组（official1、official2、official3）
```
