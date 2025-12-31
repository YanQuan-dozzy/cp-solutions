# 1020 Delete At Most Two Characters · 最多删两个字符

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1020 Delete At Most Two Characters（35 分） |
| 考点 | 不同子序列计数、按删除数分层 DP |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(n)，n ≤ 10⁶ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805149732552704>（1020 Delete At Most Two Characters）
> 时限 200 ms / 内存 65536 KB；本题 35 分，作者 CAO, Peng
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given a string which contains only lower case English letters, how many different strings you can get after deleting **AT MOST TWO** characters in it?

### 输入格式

Each input file contains one test case, which gives the string whose length is in $$[3, 10^6]$$.

### 输出格式

Print in a line the number of different strings you can get after deleting at most 2 characters.

### 提示

Deleting 0 character gets `ababcc`.

Deleting 1 character gets `babcc`, `aabcc`, `abbcc`, `abacc` and `ababc`. 

Deleting 2 character gets `abcc`, `bbcc`, `bacc`, `babc`, `aacc`, `aabc`, `abbc`, `abac` and `abab`.

### 样例

输入：
```text
ababcc
```

输出：
```text
15
```

## 题意

给定只含小写字母的串，问删掉**至多 2 个**字符能得到多少种不同的串。

## 思路

删 0 个只有 1 种；删 1 个、删 2 个分别对应「长度 n-1、n-2 的不同子序列个数」，因此按**删除数**分层做经典的「不同子序列」DP。

设 `E[i][d]` 为前 i 个字符删掉恰好 d 个得到的不同串数，则
`E[i][d] = E[i-1][d] + E[i-1][d-1] - E[p-1][p-i+d]`，其中 p 是 `s[i-1]` 上一次出现的位置。修正项是「同一个串被算了两遍」的部分，因为 d ≤ 2，只有距离不超过 2 的上次出现才会产生非零修正，所以整个 DP 是 O(n)、O(n) 空间。

答案 = `1 + E[n][1] + E[n][2]`。

## 实现要点

* 修正项的下标换算容易写错：`k = p - i + d` 必须落在 `[0, 2]` 内才有效；
* `p` 用「上一次出现位置」而不是「上一次出现的前缀」，否则重复计算；
* 答案最大约 n²/2，`long long`；
* 本题与「不同子序列」模板的区别是把长度维换成了删除数维，但要验证 `E[0][0] = 1` 和边界 `d > i` 时取 0。

## 验证

样例 `ababcc` → 15；与暴力枚举全部删 0/1/2 个字符的结果对拍 150 组随机串全部一致。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.025 s / 24.4 MB，提交号 `2127593406467870720`。
