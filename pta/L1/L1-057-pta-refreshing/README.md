# L1-057 PTA使我精神焕发

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-057 |
| 考点 | 输出 / 入门 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(1) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=1111914599408664576>（L1-057 PTA使我精神焕发）
> 时限 400 ms / 内存 65536 KB；本题 5 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

![PTA使我精神焕发.jpg](~/78bb2f69-9b35-4ee3-93a3-3c660c1e8f55.jpg)


以上是湖北经济学院同学的大作。本题就请你用汉语拼音输出这句话。

### 输入格式

本题没有输入。

### 输出格式

在一行中按照样例输出，以惊叹号结尾。

### 样例

输入：
```text
无
```

输出：
```text
PTA shi3 wo3 jing1 shen2 huan4 fa1 !
```

## 题意

没有输入，输出一行拼音 `PTA shi3 wo3 jing1 shen2 huan4 fa1 !`。

## 思路

直接输出即可。

## 实现要点
- 每个字的声调数字不能省；
- 感叹号前有一个空格。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 1 组全部通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（printf 直接输出常量串）
sol.py     Python 3 实现（sys.stdout.write 直接输出，无输入）
samples/   官方样例 1 组（official1）
```
