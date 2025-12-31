# C · 取模

> 2022 国赛 C/C++ C 组 · 编程 · ★★★ · 数论 / 公倍数前缀 · 洛谷 [P8807](https://www.luogu.com.cn/problem/P8807)
> 组别：C/C++ C 组

## 题面

> 官方题面取自蓝桥云课 [《第十三届蓝桥杯大赛软件赛决赛C/C++ 大学 C 组》第 3 题（C 题）](https://www.lanqiao.cn/paper/3827/problem/2206/)，原文照录。

#### 问题描述

给定 $n, m$, 问是否存在两个不同的数 $x, y$ 使得 $1 \leq x<y \leq m$ 且 $n \bmod x=$ $n \bmod y$ 。

#### 输入格式

输入包含多组独立的询问。

第一行包含一个整数 $T$ 表示询问的组数。

接下来 $T$ 行每行包含两个整数 $n, m$, 用一个空格分隔, 表示一组询问。

#### 输出格式

输出 $T$ 行, 每行依次对应一组询问的结果。如果存在, 输出单词 Yes; 如果不存在, 输出单词 No。

#### 样例输入

```text
3
1 2
5 2
999 99
```

#### 样例输出

```text 
No
No
Yes
```

#### 评测用例规模与约定

对于 $20 \\%$ 的评测用例, $T \leq 100, n, m \leq 1000$;

对于 $50 \\%$ 的评测用例, $T \leq 10000, n, m \leq 10^{5}$;

对于所有评测用例, $1 \leq T \leq 10^{5}, 1 \leq n \leq 10^{9}, 2 \leq m \leq 10^{9}$ 。

## 题意

每组询问给出 n、m，判断是否存在 $1\le x<y\le m$ 使 $n\bmod x=n\bmod y$。

## 思路

若所有余数两两不同，则 $n\bmod i$ 只能依次取 $0,1,\dots,i-1$，等价于对所有 $i\le m$ 都有 $i\mid(n+1)$，即 $\operatorname{lcm}(1,\dots,m)\mid(n+1)$。预处理 lcm 前缀（超过 $10^9+1$ 即停止）：能整除则 No，否则 Yes。

## 实现要点

- `lc[k] = lcm(1..k)`，下标从 1 开始。
- lcm 增长很快，前缀超过上界即可停止；`m ≥ 前缀长度` 时一定不能整除，输出 Yes。

## 坑点

- lcm 相乘前先除 gcd，并防止中间乘积溢出。
- 判定方向不要反：lcm 整除 n+1 才是 No。

## 验证

官方样例 1/1 通过：

```bash
g++ -O2 -std=c++17 -o sol sol.cpp
./sol < samples/official1.in
# No
# No
# Yes
```

三组询问 `(1,2) (5,2) (999,99)` 程序依次输出 `No No Yes`，与样例一致。

## 文件

- `sol.cpp`：lcm 前缀整除判定。
- `samples/official1.in` / `.out`：三组询问 → No / No / Yes。
