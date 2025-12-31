# 1025 Keep at Most 100 Characters · 最多保留 100 个字符

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1025 Keep at Most 100 Characters（35 分） |
| 考点 | 不同子序列计数、按长度 DP、去重 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(n · 100)，n ≤ 1000 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1038430487337271296>（1025 Keep at Most 100 Characters）
> 时限 150 ms / 内存 65536 KB；本题 35 分，作者 CAO, Peng
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given a string which contains only lower case letters, how many different non-empty strings you can get if you can keep **AT MOST** 100 characters in the original order? (Note: The string obtained is a "sub-sequence" of the original string.)

### 输入格式

Each input file contains one test case, which is only one line containing the string whose length is no larger than 1000.

### 输出格式

Output the number of different non-empty strings if you can only keep at most 100 characters. **Since the answer might be super large, you only need to output the answer modulo 1000000007.**

### 提示

The strings are:

`a`, `b`, `c`, `aa`, `ab`, `ac`, `ba`, `bc`, `aab`, `aaa`, `aac`, `aba`, `abc`, `bac`, `aaba`, `aabc`, `abac`, `aaac`, and `aabac`.

### 样例

输入：
```text
aabac
```

输出：
```text
19
```

## 题意

给定小写字母串（长度 ≤ 1000），问保留**至多 100 个**字符（保持原顺序）能得到多少个不同的非空串，答案对 10⁹+7 取模。

## 思路

经典的「不同子序列」计数，按长度分层：`dp[k]` = 当前前缀中长度为 k 的不同子序列个数。加入字符 c 时，新出现的子序列是「旧的长度 k-1 的子序列 + c」，但其中有一部分在上次出现 c 时已经算过，要减掉：

> `dp'[k] = dp[k] + dp[k-1] − last[c][k-1]`

其中 `last[c][k]` 记录**上一次遇到 c 之前**的 `dp[k]`。因为只关心长度 ≤ 100，整个 DP 是 O(n·100)。

## 实现要点

* `last[c][0]` 也要记录（恒为 1，代表空串），漏掉会导致每个位置都多算；
* 长度上限是 100，不需要算到 n；
* 答案要减去空串（只统计 k ≥ 1）；
* 每步都要取模，减法后补正。

## 验证

官方样例 `aabac` → 19；与暴力枚举全部 2ⁿ−1 个子序列在长度 ≤ 10 的随机串上对拍一致。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.003 s / 0.6 MB，提交号 `2127593626614296576`。
