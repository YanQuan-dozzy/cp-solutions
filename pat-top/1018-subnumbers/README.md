# 1018 Subnumbers · 所有子数之和

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1018 Subnumbers（35 分） |
| 考点 | 计数贡献法、模运算、前缀计数 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(|N|)，|N| < 10⁵ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805150219091968>（1018 Subnumbers）
> 时限 200 ms / 内存 65536 KB；本题 35 分，作者 CAO, Peng
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given a positive integer $$N$$, let us define a **subnumber** of $$N$$ as a consecutive number of digits **NOT starting with 0**. For example if $$N = 1021$$, it has 7 subnumbers, namely, 1, 10, 102, 1021, 2, 21 and 1 (again). Here is your task: please calculate the sum of all the subnumbers of $$N$$. For 1021, the sum is 1+10+102+1021+2+21+1 = 1158. Since the result may be very large, output the answer modulo 1000000007 ($$10^9 + 7$$) please.

### 输入格式

Each input file contains one test case, which gives the integer $$N$$ ($$0 < N < 10^{100000}$$) in a line.

### 输出格式

Print in a line the sum of all $$N$$'s subnumbers (modulo 1000000007).

### 样例

输入：
```text
1234567890123456789
```

输出：
```text
332876913
```

## 题意

把 N 的十进制表示看作字符串，一个「subnumber」是任意一段**不以 0 开头**的连续数字子串（可以重复出现）。求所有 subnumber 的数值之和，对 10⁹+7 取模。

## 思路

按位统计贡献。设第 i 位数字为 d，权值为 `G[i] = 1 + 10 + … + 10^(n-1-i)`（以 i 为起点、任意终点时的位置权重和）。

包含第 i 位、且以 i 为「非零起点或其右侧」的合法子串个数 = 前缀中非零数字的个数 `cnt`（这些位置都能作为起点而不违反「不以 0 开头」）。于是第 i 位的总贡献是 `d · cnt · G[i]`，累加取模即可。

## 实现要点

* `G` 从右往左递推：`G[n-1] = 1`，`G[i] = 1 + 10·G[i+1]`；
* `cnt` 在遇到非零数字时先自增，再参与计算（第 i 位自己也能作为起点）；
* 中间结果会超过 32 位，用 `long long` 并对每步取模；
* 输入长度可达 10⁵，按字符串读，不能转整数。

## 验证

样例 `1234567890123456789` → 332876913；另用暴力枚举全部合法子串对长度 ≤ 6 的随机数逐一核对一致。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.005 s / 1.5 MB，提交号 `2127593281907048448`。
