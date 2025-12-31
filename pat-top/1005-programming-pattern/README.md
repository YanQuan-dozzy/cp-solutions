# 1005 Programming Pattern · 出现次数最多的定长子串

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1005 Programming Pattern（35 分） |
| 考点 | 后缀数组、倍增、字典序最小 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(L log L)，L ≤ 1048576 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805154748940288>（1005 Programming Pattern）
> 时限 800 ms / 内存 65536 KB；本题 35 分，作者 HOU, Qiming
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Programmers often have a preference among program constructs. For example, some may prefer `if(0==a)`, while others may prefer `if(!a)`. Analyzing such patterns can help to narrow down a programmer's identity, which is useful for detecting plagiarism.

Now given some text sampled from someone's program, can you find the person's most commonly used pattern of a specific length?

### 输入格式

Each input file contains one test case. For each case, there is one line consisting of the pattern length $$N$$ ($$1\le N\le 1048576$$), followed by one line no less than $$N$$ and no more than 1048576 characters in length, terminated by a carriage return `\n`. The entire input is case sensitive.

### 输出格式

For each test case, print in one line the length-$$N$$ substring that occurs most frequently in the input, followed by a space and the number of times it has occurred in the input. If there are multiple such substrings, print the lexicographically smallest one.

Whitespace characters in the input should be printed as they are. Also note that there may be multiple occurrences of the same substring overlapping each other.

### 样例

**样例 1**

输入：
```text
4
//A can can can a can.
```

输出：
```text
 can 4
```

**样例 2**

输入：
```text
3
int a=~~~~~~~~~~~~~~~~~~~~~0;
```

输出：
```text
~~~ 19
```

## 题意

给定长度 N 和一段文本（长度不超过 1048576），求文本中出现次数最多的长度为 N 的子串；次数相同输出字典序最小的那个。重叠出现也要计数。

## 思路

对文本建后缀数组（倍增 + 计数排序，O(L log L)），任意长度 N 的子串就变成「后缀的前 N 个字符」。

把后缀数组按「前 N 个字符」分组：后缀 p[i] 与 p[i-1] 的前 N 字符相同，当且仅当它们的 LCP ≥ N，所以只需要扫一遍相邻后缀的 LCP，连续 ≥ N 的一段就是同一个子串，段长即出现次数。取次数最多、字典序最小（即后缀数组里最早的起点）的那一段。

## 实现要点

* 文本可能含空格和任意可打印字符，必须用 `getline` 读入，并去掉 Windows 的 `\r`；
* LCP 用 Kasai 算法 O(L) 求出；比较时注意子串不越界（`i + N <= len`）；
* 加一个唯一最小哨兵可以省掉边界特判；
* 输出时要原样打印子串（包括空格），只去掉末尾换行。

## 验证

官方样例 1：`4` + `//A can can can a can.` → `" can 4"`（前导空格必须保留）；样例 2：`3` + `int a=~~~~...~0;` → `~~~ 19`。

## 文件

```
sol.cpp       C++17 题解
sol.c         C11 题解
sol.py        Python 3 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```
