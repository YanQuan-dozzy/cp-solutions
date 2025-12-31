# E · 数据库

> 2024 国赛 Java B 组 · 编程 · ★★★★ · 洛谷 [P12256](https://www.luogu.com.cn/problem/P12256)
> 组别：Java B 组
> 验证：官方样例 1/1 通过

## 题面

> 官方题面取自蓝桥云课 [《第十五届蓝桥杯大赛软件赛国赛Java 大学 B 组》第 5 题（E 题）](https://www.lanqiao.cn/paper/5352/problem/20144/)，原文照录。

#### 问题描述

小蓝最近设计了一款 “阅后即焚” 数据库，顾名思义这个数据库只有两种操作：增加一条数据和删除一条数据。简言之，这款数据库中只有一个表，且这个表只有两列：id 和 value，其中每条数据都有一个独一无二的编号 id，value 则是这条数据对应的存储内容。

数据库操作语句有且仅有两种：

1. INSERT id value：插入一条新的数据，编号为 id，内容为 value。

2. DELETE id：删除编号为 id 的数据。

现在给出 $N$ 条数据库语句，我们保证按照给出的语句顺序执行是合法的，合法指的是：INSERT 时数据库中一定不存在编号为 id 的数据，DELETE 时数据库中一定存在编号为 ${id}$ 的数据，且同一个编号 id 不会被 INSERT / DELETE 多次。

你可以任意调整这些语句的执行顺序，现在请问一共有多少个不同的语句执行顺序，能够使得调整之后的语句顺序依旧是合法的并且按序执行之后数据库内容和给出的初始语句顺序执行后的结果一致。结果一致指的是二者包含的 id 集合是相同的，并且相同的 id 对应的 value 也是相同的。

#### 输入格式

第一行一个整数 $N$ 表示有 $N$ 条数据库语句。

接下来输入 $N$ 行，每行一条数据库语句。

#### 输出格式

一行一个整数，表示答案。由于答案可能过大，请将答案对 1000000007 取模之后输出。试题E：数据库

#### 样例输入

```text
4
INSERT 1 1
INSERT 2 2
DELETE 1
DELETE 2
```

#### 样例输出

```text
6
```

#### 样例说明

一共有 6 种不同的排列方式：

<table><tr><td>1</td><td>2</td><td>3</td><td>4</td><td>5</td><td>6</td></tr><tr><td>INSERT 1 1</td><td>INSERT 1 1</td><td>INSERT 2 2</td><td>INSERT 2 2</td><td>INSERT 1 1</td><td>INSERT 2 2</td></tr><tr><td>INSERT 2 2</td><td>INSERT 2 2</td><td>INSERT 1 1</td><td>INSERT 1 1</td><td>DELETE 1</td><td>DELETE 2</td></tr><tr><td>DELETE 1</td><td>DELETE 2</td><td>DELETE 1</td><td>DELETE 2</td><td>INSERT 2 2</td><td>INSERT 1 1</td></tr><tr><td>DELETE 2</td><td>DELETE 1</td><td>DELETE 2</td><td>DELETE 1</td><td>DELETE 2</td><td>DELETE 1</td></tr></table>

他们都是合法的并且执行完后数据库中的内容都一样：没有任何数据。

#### 评测用例规模与约定

对于 $30$% 的评测用例：$1 \leq  N \leq  {10}$。

对于 $60$% 的评测用例：$1 \leq  N \leq  {1000}$。

对于 $100$% 的评测用例：$1 \leq  N \leq  {10}^{5}$ ，id和 value均是 32 位有符号整数。

## 思路

把每条语句看成一个元素。对一个被删除的编号 `id`，它的 `INSERT` 必须排在自己的 `DELETE` 前面，否则 `DELETE` 时该编号不存在、不合法；除此之外，不同编号之间没有任何先后约束：

- 成对出现的 `INSERT id`、`DELETE id` 构成一条长度为 2 的链；
- 只插入、不删除的编号对应一个长度为 1 的孤立元素。

最终数据库内容只由「哪些编号有 `DELETE`」决定，与执行顺序无关，所以合法排列就是这些**互不相交的链**的线性扩展。不相交链的线性扩展数为：

$$
\frac{N!}{\prod \text{链长}!} = \frac{N!}{2^p}
$$

其中 $p$ 是 `DELETE` 语句条数。模数 $10^9+7$ 是质数，除以 $2^p$ 换成乘 $2$ 的逆元 $p$ 次。

## 实现要点

- 只需统计 `DELETE` 的条数，`id`、`value` 都不需要解析。
- 阶乘边乘边取模；$2^{-1}\bmod (10^9+7)=(10^9+7+1)/2=500000004$。
- 输入用 `BufferedReader`，按行首单词判断语句类型。

## 坑点

- 模意义下不能直接做除法，必须乘逆元；$10^9+7$ 为质数，费马小定理适用。
- `value` 相同的两条记录仍是不同编号，不能合并成一条链。
- 只插入不删除的编号没有前驱约束，位置任意，不要误给它配 `DELETE`。
- 阶乘每一步都要取模，$N!$ 本身远超 `long` 范围。

## 验证

```bash
javac -encoding UTF-8 -d . sol.java && java sol < samples/official1.in
# 6
```

官方样例 1/1 通过。样例有 2 对插入/删除，答案 $4!/(2!\cdot2!)=24/4=6$，与题面枚举的 6 种排列完全一致。

## 文件

- `sol.java`
- `samples/official1.in` / `official1.out`
