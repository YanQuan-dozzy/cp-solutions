# G · 回文字符串

> 2024 省赛 Java A 组 · 编程 · ★★★ · Z 函数
> 洛谷：暂无收录
> 验证：官方样例 1/1 通过

## 题面

> 官方题面取自蓝桥云课 [《第十五届蓝桥杯大赛软件赛省赛Java 大学 A 组》第 7 题（G 题）](https://www.lanqiao.cn/paper/4399/problem/19718/)，原文照录。

#### 问题描述

小蓝最近迷上了回文字符串，他有一个只包含小写字母的字符串 $S$，小蓝可以往字符串 $S$ 的开头处加入任意数目个指定字符： $\text{l、q、b}$（$\text{ASCII}$ 码分别为： ${108}\text{、}{113}\text{、}{98}$）。小蓝想要知道他是否能通过这种方式把字符串 $S$ 转化为一个回文字符串。

#### 输入格式

输入的第一行包含一个整数 $T$，表示每次输入包含 $T$ 组数据。

接下来依次描述 $T$ 组数据。

每组数据一行包含一个字符串 $S$ 。

#### 输出格式

输出 $T$ 行，每行包含一个字符串，依次表示每组数据的答案。如果可以将 $S$ 转化为一个回文字符串输出 `Yes`，否则输出 `No`。

#### 样例输入

```text
3
gmgqlq
pdlbll
aaa
```


#### 样例输出

```text
Yes
No
Yes
```

#### 样例说明

对于 $\text{gmgqlq}$，可以在前面加上 $\text{qlq} \rightarrow  \text{qlqgmgqlq}$ 转化为一个回文字符串；

对于 $\text{pdlbll}$，无法转化为一个回文字符串；

对于 $\text{aaa}$，本身就是一个回文字符串。

#### 评测用例规模与约定

对于 ${50}\\%$ 的评测用例， $1 \leq \left| S\right| \leq {1000}$，其中 $\left| S\right|$ 表示字符串 $S$ 的长度；

对于所有评测用例， $1 \leq T \leq {10},1 \leq \sum \left| S\right| \leq {10}^{6}$ 。

## 思路

T = P + S 回文 ⇔ S 切成 A+B，A 回文且 B 全是 {l,q,b}。用 Z 函数判「前缀 L 是否回文」
（S + '#' + reverse(S)），再从后往前标记后缀是否全可补。

## 实现要点

- Z 函数 O(n)。
- 分隔符用不在字符集里的字符。

## 坑点

- 可补字符只有 l、q、b。
- L = 0 表示整串都要可补。
- Σ|S| ≤ 10^6，必须 O(n)。

## 验证

```bash
javac -encoding UTF-8 -d . sol.java && java sol < samples/official1.in
# Yes
No
Yes
```

官方样例与答案见上。

## 文件

- `sol.java`
- `samples/official1.in` / `.out`
