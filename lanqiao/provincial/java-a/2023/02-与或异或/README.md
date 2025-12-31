# B · 与或异或

> 2023 省赛 Java A 组 · 结果填空 · ★★★ · 枚举 / 位运算
> 洛谷 [P13877](https://www.luogu.com.cn/problem/P13877)
> 答案：30528

## 题面

> 官方题面取自蓝桥云课 [《第十四届蓝桥杯大赛软件赛省赛Java 大学 A 组》第 2 题（B 题）](https://www.lanqiao.cn/paper/3871/problem/3552/)，原文照录。

#### 问题描述

小蓝有一张门电路的逻辑图，如下图所示：

![图片描述](https://dn-simplecloud.shiyanlou.com/questions/uid1331660-20230707-1688696474891)

图中每个三角形代表着一种门电路，可能是与门、或门、异或门中的任何一种，它接受上一层中的两个圆形中的数据作为输入，产生一个输出值输出到下一级 (如图中箭头所示)。图中圆形表示的是暂存的输出结果，取值只可能是 $0$ 或 $1$，为了便于表示我们用 $\operatorname{arr}[i][j]$ 表示第 $i(0 \leq i \leq 4)$ 行第 $j(0 \leq j \leq i)$ 个圆形的值。其中 $\operatorname{arr}[0]=(\operatorname{In}[0], \operatorname{In}[1], \operatorname{In}[2], \operatorname{In}[3], \operatorname{In}[4])$ 表示的是输入数据，对于某个 $\operatorname{arr}[i][j](i \leq 0)$，计算方式为 $\operatorname{arr}[i][j]=\operatorname{arr}[i-1][j]$ op $\operatorname{arr}[i-1][j+1]$，其中 $o p$ 表示的是将 $\operatorname{arr}[i-1][j]$、$\operatorname{arr}[i-1][j+1]$ 作为输入，将 $\operatorname{arr}[i][j]$ 作为输出的那个门电路, 与门、或门、异或门分别对应于按位与 $(\&) 、$ 按位或 $(1)$ 、按位异或 (^) 运算符。

现在已知输入为 $\operatorname{In}[0]=1, \operatorname{In}[1]=0, \operatorname{In}[2]=1, \operatorname{In}[3]=0, \operatorname{In}[4]=1$，小蓝想要使得最终的输出 $O u t$ 的值为 1，请问一共有多少种不同的门电路组合方式？其中上图中显示的就是一种合法的方式。

#### 答案提交

这是一道结果填空的题，你只需要算出结果后提交即可。本题的结果为一个整数，在提交答案时只填写这个整数，填写多余的内容将无法得分。

## 思路

第 1 层有 4 个门、第 2 层 3 个、第 3 层 2 个、第 4 层 1 个，共 10 个门，每个门独立地取「与 / 或 / 异或」之一，
组合总数为 $3^{10}=59049$，直接枚举所有组合（把编号写成三进制 0/1/2 即可）按金字塔逐层算出 `Out`，
统计 `Out==1` 的组合个数，得到 **30528**。

## 实现要点

- 把 10 个门的运算符编码成 0..59048 的三进制数，`ops[i] = mask / 3^i % 3`。
- 每轮用上一行相邻两数算出新一行，行长度 5→4→3→2→1。
- 结果填空，程序直接输出答案。

## 坑点

- 门之间是**互相独立**的：一层里每个位置可以选不同的运算符，不要误以为整层共用一个运算符。
- 按位与 `&`、或 `|`、异或 `^` 的优先级低于 `==`，写在同一行时务必加括号。
- 题面里「$\operatorname{arr}[i][j](i \leq 0)$」应为 $i \ge 1$，是官方笔误。

## 验证

```bash
javac -encoding UTF-8 -d . sol.java && java sol
# 30528
```

结果填空题官方无样例，程序输出 30528 与标准答案一致（另用 Python `itertools.product` 独立枚举核对）。

## 文件

- `sol.java`
