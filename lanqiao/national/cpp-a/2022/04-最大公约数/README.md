# D · 最大公约数

> 2022 国赛 C/C++ A 组 · 编程 · ★★★★ · 洛谷 [P8792](https://www.luogu.com.cn/problem/P8792)
> 组别：C/C++ A 组

## 题面

> 官方题面取自蓝桥云课 [《第十三届蓝桥杯大赛软件赛决赛C/C++ 大学 A 组》第 4 题（D 题）](https://www.lanqiao.cn/paper/3825/problem/1006/)，原文照录。

#### 题目描述

对于给出的 $n$ 个询问，每次求有多少个数对 $(x,y)$，满足 $a \le x \le b$，$c \le y \le d$，且 $\gcd(x,y) = k$，$\gcd(x,y)$ 函数为 $x$ 和 $y$ 的最大公约数。

#### 输入描述

第一行一个整数 $n$，接下来 $n$ 行每行五个整数，分别表示 $a,b,c,d,k$。

其中， $1 \le n,k \le 5 \times 10^4$，$1 \le a \le b \le 5 \times 10^4$，$1 \le c \le d \le 5 \times 10^4$。

#### 输出描述

共 $n$ 行，每行一个整数表示满足要求的数对 $(x,y)$ 的个数。

#### 输入输出样例

##### 示例 1

>输入

```txt
2
2 5 1 5 1
1 5 1 5 2
```

>输出

```txt
14
3
```



## 题意

有 $n$ 组询问，每组给出 $a,b,c,d,k$，统计满足 $a\le x\le b$、$c\le y\le d$ 且 $\gcd(x,y)=k$ 的数对 $(x,y)$ 的个数。其中 $n,k\le 5\times10^4$，坐标上界 $5\times10^4$，逐行输出每组答案。

## 思路

$\gcd(x,y)=k$ 等价于 $\gcd(x/k,y/k)=1$。把询问区间按 $k$ 缩放后，用莫比乌斯反演统计互质数对：$F(x,y)=\sum_{d\le \min(x,y)}\mu(d)\lfloor x/d\rfloor\lfloor y/d\rfloor$，再用二维容斥得到矩形 $[a,b]\times[c,d]$ 的答案。

## 实现要点

- 线性筛求莫比乌斯函数 $\mu$，并预处理其前缀和。
- $F(x,y)$ 用整除分块加速：对相同 $\lfloor x/d\rfloor,\lfloor y/d\rfloor$ 的区间合并，单次 $O(\sqrt N)$。
- 矩形容斥：$F(b,d)-F(a-1,d)-F(b,c-1)+F(a-1,c-1)$。
- 缩放区间：左端点向上取整 $\lceil a/k\rceil$、$\lceil c/k\rceil$，右端点向下取整 $b/k$、$d/k$。

## 坑点

- 直接枚举数对或枚举公约数是 $O(n\cdot N)$，会超时；必须莫比乌斯反演 + 整除分块。
- 容斥四个角不要漏；缩放后区间可能为空，$F(x,y)$ 在 $x\le0$ 或 $y\le0$ 时返回 0。

## 验证

- `official1.in` 两组询问输出 `14`、`3`，与样例一致。
- 本地官方样例 1/1 通过。

## 文件

- `sol.cpp` —— 莫比乌斯反演 + 整除分块，统计矩形内 $\gcd=k$ 的数对个数。
