# 1015 Letter-moving Game · 移字母游戏

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1015 Letter-moving Game（35 分） |
| 考点 | 子序列匹配、贪心、区间不变式 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(|S|·|T|)，长度 ≤ 1000 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805151045369856>（1015 Letter-moving Game）
> 时限 200 ms / 内存 65536 KB；本题 35 分，作者 CAO, Peng
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Here is a simple intersting letter-moving game. The game starts with 2 strings S and T consist of lower case English letters. S and T contain the same letters but the orders might be different. In other words S can be obtained by shuffling letters in String T. At each step, you can move one arbitrary letter in S either to the beginning or to the end of it. How many steps at least to change S into T?

### 输入格式

Each input file contains one test case. For each case, the first line contains the string S, and the second line contains the string T. They consist of only the lower case English letters and S can be obtained by shuffling T's letters. The length of S is no larger than 1000.

### 输出格式

For each case, print in a line the least number of steps to change S into T in the game.

### 官方样例说明

```
(0) starts from iononmrogdg
(1) Move the last g to the beginning: giononmrogd
(2) Move m to the end: giononrogdm
(3) Move the first o to the end: ginonrogdmo
(4) Move r to the end: ginonogdmor
(5) Move the first n to the end: gionogdmorn
(6) Move i to the end: gonogdmorni
(7) Move the first n to the end: googdmornin
(8) Move the second g to the end: goodmorning
```

### 样例

输入：
```text
iononmrogdg
goodmorning
```

输出：
```text
8
```

## 题意

给定两个**字母构成相同**的串 S 和 T，每一步可以把 S 中任意一个字母移到串首或串尾，问最少多少步把 S 变成 T。

## 思路

关键观察：一次「移到首/尾」只会把被移动的字母送到两端，因此**没被移动过的字母在结果串里一定连成一段连续区间**，并且保持它们在 S 中原来的相对顺序。

反过来，只要 T 的某个连续子串是 S 的子序列，这一段字母就可以「原地不动」，其余字母分别被移到它前面或后面。于是答案为 `|S| - max{ T 的连续子串中，是 S 的子序列的最长长度 }`。

枚举 T 的每个起点，用双指针在 S 里贪心匹配（每个字母取最早可用位置），得到以该起点开头能保留的最长长度，取全局最大。

## 实现要点

* 匹配用贪心（在 S 中找最早出现位置）即可，因为字母集合相同、只需要判断子序列关系；
* O(n²) 对 1000 完全够，不必上更复杂的 LCS；
* 答案 = n - 最长可保留段，注意 S、T 长度相同；
* 本题样例 `iononmrogdg → goodmorning` 答案为 8，可保留段是 `ood`（或 `ing`）长度 3。

## 验证

官方样例：`iononmrogdg` / `goodmorning` → 8。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.004 s / 0.6 MB，提交号 `2127593159926673408`。
