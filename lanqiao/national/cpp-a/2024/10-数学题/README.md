# J · 数学题

> 2024 国赛 C/C++ A 组 · 编程 · ★★★★★★★ · 数论 / 整除分块 / 杜教筛
> 洛谷 [P10584](https://www.luogu.com.cn/problem/P10584)
> 组别：C/C++ A 组

## 题面

> 官方题面取自蓝桥云课 [《第十五届蓝桥杯大赛软件赛国赛C/C++ 大学 A 组》第 10 题（J 题）](https://www.lanqiao.cn/paper/5357/problem/20146/)，原文照录。

#### 问题描述

求 $$\sum_{i=1}^{n} \sum_{j=1}^{m} | f(i j)|$$，其中 $| f(x)|$ 当 $x$ 是完全平方数时为 $1$，否则为 $0$。

#### 输入格式

输入一行包含两个正整数，用一个空格分隔，表示题目描述中的 $n$ 和 $m$。

#### 输出格式

输出一行包含一个正整数表示答案。提示：数据保证答案不会超出 `unsigned long long` 表示范围。

#### 样例输入 1

```text
2 3
```

#### 样例输出 1

```text
2
```

#### 样例输入 2

```text
1000000000 1000000000
```

#### 样例输出 2

```text
12735999860
```

#### 评测用例规模与约定

对于 $15\\%$ 的评测用例，$n, m ≤ 10^5$；

对于 $30\\%$ 的评测用例，$n ≤ 10^7$，$m ≤ 10^9$；

对于 $50\\%$ 的评测用例，$n, m ≤ 10^{11}$；

对于 $70\\%$ 的评测用例，$n, m ≤ 10^{15}$；

对于所有评测用例，$1 ≤ n, m ≤ 1.5 \times 10^{16}$。

## 题意

统计 $1\le i\le n,\ 1\le j\le m$ 中 $ij$ 为完全平方数的有序对数。

## 思路

把每个数写成「平方因子 × 平方自由核」。$ij$ 为平方数，当且仅当 $i$ 与 $j$ 的平方自由核相同。

按平方自由核 $k$ 计数：核为 $k$ 的 $i$ 有 $\lfloor\sqrt{n/k}\rfloor$ 个，$j$ 有 $\lfloor\sqrt{m/k}\rfloor$ 个，于是

$$\text{答案}=\sum_{k=1}^{\min(n,m)} \mu^2(k)\left\lfloor\sqrt{\frac nk}\right\rfloor\left\lfloor\sqrt{\frac mk}\right\rfloor.$$

- 整除分块：把 $k$ 分成 $\lfloor\sqrt{n/k}\rfloor$、$\lfloor\sqrt{m/k}\rfloor$ 都不变的区间 $[l,r]$，区间内贡献为 $(\operatorname{Sf}(r)-\operatorname{Sf}(l-1))xy$。
- $\operatorname{Sf}(x)$ 为不超过 $x$ 的平方自由数个数：

$$\operatorname{Sf}(x)=\sum_{d\le\sqrt x}\mu(d)\left\lfloor\frac{x}{d^2}\right\rfloor.$$

- $\mu$ 的前缀和用杜教筛：$S(x)=1-\sum_{l=2}^{x}S(\lfloor x/l\rfloor)(r-l+1)$；小阈值内线性筛预处理。

直接枚举 $k$ 到 $10^{16}$ 必然超时；整除分块把外层区间压到亚线性，杜教筛把大上界的 $\mu$ 前缀和降到 $O(x^{2/3})$ 量级。

## 实现要点

- 线性筛预处理 $B=10^6$ 内的 $\mu$、$\mu$ 前缀、平方自由数前缀。
- `djsMu(x)` 杜教筛求 $\mu$ 前缀和，`squarefree(x)` 按 $v=\lfloor x/d^2\rfloor$ 分块求平方自由数个数，均带记忆化。
- 整除分块右端 `r=min(n/(x*x), m/(y*y))`，其中 `x=isqrt(n/l)`、`y=isqrt(m/l)`。
- 开方用 `sqrtl` 后上下校正，避免浮点误差；答案用 `unsigned long long` 累计。

## 坑点

- 平方自由数个数不是 $\mu$ 前缀，需要经 $\sum\mu(d)\lfloor x/d^2\rfloor$ 转换。
- 整除分块右端由两个除法共同决定，漏掉任一维会越界或重复计数。
- 中间乘积可能很大，开方与整除环节注意 `long long`；最终答案不超 `unsigned long long`。

## 验证

```bash
g++ -std=c++17 -O2 -o sol sol.cpp
./sol < samples/official1.in
# 2
./sol < samples/official2.in
# 12735999860（与 official2.out 一致，耗时约 0.04s）
```

官方样例 2/2 通过。

## OJ 实测

- 蓝桥云课 OJ：**85%**，未满分
- 实测对象：题号 `20146` 的 C++ 实现（`sol.cpp`）；结论按题记，同一题在其他组别目录的副本不重复提交。
- 未满分原因：题解区没有可用的 C++ 代码（0 份候选），未能再提高。
- 判题数据：`samples/judge*.in|out` 共 1 组（平台「下载输入/输出数据」）。

## 文件

- `sol.cpp`
- `samples/official1.in` / `.out`
- `samples/official2.in` / `.out`
