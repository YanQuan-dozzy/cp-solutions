# C · 25 之和

> 2025 省赛第二场 C/C++ B 组 · 编程 · ★ · 洛谷 [P12339](https://www.luogu.com.cn/problem/P12339)
> 组别：C/C++ B 组 · Python B 组
> 同题也出现在：Python B 组

## 题面

> 官方题面取自洛谷 [P12339](https://www.luogu.com.cn/problem/P12339)，原文照录。

小蓝最近对求和很着迷，给定一个正整数 $n$，他想求从 $n$ 开始的连续 $25$ 个整数的和，即 $n + (n + 1) + (n + 2) + \cdots + (n + 24)$，请帮帮他吧。

## 题意

给定 $n$，输出 $n+(n+1)+\cdots+(n+24)$，即 $25n+300$。

## 思路

25 项等差数列，首项 $n$、末项 $n+24$、项数 25，用「首末相加乘项数除二」：

$$S=25\cdot\frac{n+(n+24)}{2}=25\cdot(n+12)=25n+300$$

样例核对：$n=1\to25+300=325$；$n=100\to2500+300=2800$，与官方样例一致。

复杂度 $O(1)$。

## 实现要点

- 直接 `printf("%lld\n", 25 * n + 300);`，不需要循环。
- 题目没给数据范围，`n` 可能很大，统一用 `long long`。

## 坑点

- **项数是 25，不是 24**：写成 $24n+300$ 会让样例 1 输出 324。
- 首末项相加除以 2 时，$(2n+24)/2=n+12$ 只在整数上整除；直接展开成 $25n+300$ 更省心，避免先除后乘的精度/顺序问题。
- `n` 若达到 $10^9$ 以上，`25*n` 在 `int` 里可能溢出，用 `long long`。

## 验证

```bash
g++ -std=c++17 -O2 -o sol sol.cpp
./sol < samples/official1.in
# 325（与 official1.out 一致）
./sol < samples/official2.in
# 2800（与 official2.out 一致）
```

官方样例 2/2 通过：$n=1\Rightarrow325$，$n=100\Rightarrow2800$。

`python .tmp_lanqiao/check.py lanqiao/provincial/cpp-b/2025-2` 中本目录报 `cpp` 通过（PASS）。

## 文件

- `sol.cpp`
- `samples/official1.in` / `.out`
- `samples/official2.in` / `.out`
