# 1026 String of Colorful Beads · 最长无重复颜色珠串

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1026 String of Colorful Beads（35 分） |
| 考点 | 滑动窗口、双指针、价值求和 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(N)，N ≤ 10⁴ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1071784456138059776>（1026 String of Colorful Beads）
> 时限 150 ms / 内存 65536 KB；本题 35 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Eva would like to buy a string of beads with no repeated colors so she went to a small shop of which the owner had a very long string of beads. However the owner would only like to cut one piece at a time for his customer. With as many as ten thousand beads in the string, Eva needs your help to tell her how to obtain the longest piece of string that contains beads with all different colors. And more, each kind of these beads has a different value. If there are more than one way to get the longest piece, Eva would like to take the most valuable one. It is guaranteed that such a solution is unique.

### 输入格式

Each input file contains one test case. Each case first gives in a line a positive integer N ($$\le$$ 10,000) which is the length of the original string in the shop. Then N positive numbers ($$\le$$ 100) are given in the next line, which are the values of the beads -- here we assume that the types of the beads are numbered from 1 to N, and the i-th number is the value of the i-th type of beads. Finally the last line describes the original string by giving the types of the beads from left to right. All the numbers in a line are separated by spaces.

### 输出格式

For each test case, print in a line the total value of the piece of string that Eva wants, together with the beginning and the ending indices of the piece (start from 0). All the numbers must be separated by a space and there must be no extra spaces at the beginning or the end of the line.

### 样例

输入：
```text
8
18 20 2 97 23 12 8 5
3 3 5 8 1 5 2 1
```

输出：
```text
66 3 6
```

## 题意

给出 N 颗珠子的颜色序列，以及每种颜色的价值。求一段**颜色互不相同**的连续子串，使长度最大；长度相同时取总价值最大的一段。输出总价值、起止下标（从 0 开始）。

## 思路

双指针（滑动窗口）维护一个「颜色互不相同」的窗口：右指针尽量右扩，遇到重复颜色就左指针右移收缩。窗口长度和窗口内价值同步维护，边走边更新最优解。

因为价值都是正数，长度相同时总价值大的等价于元素价值和大，直接比较即可。

## 实现要点

* 窗口内每种颜色只出现一次，用 `cnt[]` 计数即可；
* 更新最优解要在「右指针无法再扩」的时刻，否则会漏掉某些窗口；
* 窗口变空时右指针要跟着前移，否则会死循环；
* 输出的是价值总和与下标，不是颜色序列。

## 验证

官方样例 → `66 3 6`（长度 4 的无重复段 `8 1 5 2`，价值 5+18+23+20 = 66）。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.005 s / 0.7 MB，提交号 `2127593656750342144`。
