# C · 分布式队列

> 2024 省赛 Java B 组 · 编程 · ★★ · 模拟 / 前缀同步计数
> 洛谷 [P11043](https://www.luogu.com.cn/problem/P11043)
> 验证：官方样例 1/1 通过，随机对拍通过

## 题面

> 官方题面取自蓝桥云课 [《第十五届蓝桥杯大赛软件赛省赛Java 大学 B 组》第 3 题（C 题）](https://www.lanqiao.cn/paper/4400/problem/19723/)，原文照录。

#### 问题描述

小蓝最近学习了一种神奇的队列：分布式队列。简单来说，分布式队列包含 $N$ 个节点（编号为 0 至 $N - 1$，其中 0 号为主节点），其中只有一个主节点，其余为副节点。

主/副节点中都各自维护着一个队列，当往分布式队列中添加元素时，都是由主节点完成的（每次都会添加元素到主节点对应的队列的尾部）；副节点只负责同步主节点中的队列。可以认为主/副节点中的队列是一个长度无限的一维数组，下标为 $0,1,2,3\ldots$，同时副节点中的元素的同步顺序和主节点中的元素添加顺序保持一致。

由于副本的同步速度各异，因此为了保障数据的一致性，元素添加到主节点后，需要同步到所有的副节点后，才具有可见性。

给出一个分布式队列的运行状态，所有的操作都按输入顺序执行。你需要回答在某个时刻，队列中有多少个元素具有可见性。

#### 输入格式

第一行包含一个整数 $N$，表示节点个数。

接下来包含多行输入，每一行包含一个操作，操作类型共有以下三种： $add$、$sync$ 和 $query$，各自的输入格式如下：

1. $add \quad element$：表示这是一个添加操作，将元素 $element$ 添加到队列中;

2. $sync \quad follower_{id}$：表示这是一个同步操作，$follower_{id}$ 号副节点会从主节点中同步下一个自己缺失的元素;

3. $query$：查询操作，询问当前分布式队列中有多少个元素具有可见性。

#### 输出格式

对于每一个 $query$ 操作，输出一行，包含一个整数表示答案。

#### 样例输入

```text
3
add 1
add 2
query
add 1
sync 1
sync 1
sync 2
query
sync 1
query
sync 2
sync 2
sync 1
query
```

样例输出

```text
0
1
1
3
```

#### 样例说明

执行到第一个 $query$ 时，队列内容如下：

$0$： $\left\lbrack {1,2}\right\rbrack$

$1$： $\left\lbrack \right\rbrack$

$2$： $\left\lbrack \right\rbrack$

两个副节点中都无元素，因此答案为 $0$。

执行到第二个 $query$ 时，队列内容如下：

$0$： $\left\lbrack {1,2,1}\right\rbrack$

$1$： $\left\lbrack {1,2}\right\rbrack$

$2$： $\left\lbrack 1\right\rbrack$

只有下标为 $0$ 的元素被所有节点同步，因此答案为 $1$ 。

执行到第三个 $query$ 时，队列内容如下：

$0$： $\left\lbrack {1,2,1}\right\rbrack$

$1$： $\left\lbrack {1,2,1}\right\rbrack$

$2$： $\left\lbrack 1\right\rbrack$

只有下标为 $0$ 的元素被所有节点同步，因此答案为 $1$。

执行到第四个 $query$ 时，队列内容如下：

$0$： $\left\lbrack {1,2,1}\right\rbrack$

$1$： $\left\lbrack {1,2,1}\right\rbrack$

$2$： $\left\lbrack {1,2,1}\right\rbrack$

三个元素都被所有节点同步，因此答案为 $3$。

#### 评测用例规模与约定

对于 ${30}\\%$ 的评测用例： $1 \leq$ 输入的操作数 $\leq {100}$ 。

对于 ${100}\\%$ 的评测用例： $1 \leq$ 输入的操作数 $\leq {2000},1 \leq N \leq {10},1 \leq follower_{id} < N$，$0 \leq element \leq {10}^{5}$ 。

## 思路

元素是按下标顺序同步的，所以「可见元素个数」就是所有节点队列长度的最小值（主节点拥有全部元素）。
于是完全不用维护队列内容：只需记住主节点长度 `mainLen` 和每个副节点已同步的个数 `synced[f]`。
`add` 让 `mainLen` 加一；`sync f` 在 `synced[f] < mainLen` 时让它加一；`query` 输出
$\min\{\text{mainLen},\ \text{synced}[1..N-1]\}$。

## 实现要点

- 输入没有结束标志，循环读到 `EOF` 为止。
- `N = 1` 时没有副节点，`query` 的答案就是 `mainLen`。
- 用 `StringBuilder` 收集所有 `query` 的答案，最后一次输出。
- 元素值本身对答案毫无影响，可以只读不用。

## 坑点

- 不要真的去模拟每个节点的队列内容，操作数虽小但没必要，且容易写错同步顺序。
- `sync` 不能超过主节点已有元素数（`synced[f] < mainLen` 才能加）。
- 输入行数不固定、可能有多余空行，按行读并跳过空行。

## 验证

```bash
javac -encoding UTF-8 -d . sol.java
java sol   # 粘贴题面样例（本目录未放 samples 文件）
# 0
# 1
# 1
# 3
```

题面样例输出为 `0 1 1 3`，程序一致；另与「真正维护 N 个队列」的朴素模拟随机对拍 60 组，全部一致。

## 文件

- `sol.java`
