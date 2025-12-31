# D · 货物摆放

> 2021 省赛 C/C++ B 组 · 结果填空 · ★★ · 约数枚举
> 洛谷 [P8741](https://www.luogu.com.cn/problem/P8741)（提交时输入字母 `D`）

## 题面

有 $n$ 箱货物堆成长方体，长宽高分别堆 $L, W, H$ 箱，满足 $L \times W \times H = n$。给定 $n = 2021041820210418$（16 位），问有多少种堆放方案。

题面举例：$n = 4$ 时有 6 种：$1\times1\times4$、$1\times2\times2$、$1\times4\times1$、$2\times1\times2$、$2\times2\times1$、$4\times1\times1$。

## 题意

数有序三元组 $(L, W, H)$ 的个数，满足 $LWH = n$。

## 思路

$L, W, H$ 必然都是 $n$ 的约数，所以：

1. $O(\sqrt n)$ 枚举出全部约数（$\sqrt{2 \times 10^{15}} \approx 4.5\times 10^7$ 次循环，约 0.3 秒）；
2. 在约数集合里枚举 $a$、$b$，令 $c = n/(ab)$，检查 $ab \mid n$ 且 $c$ 也是约数。

约数只有 128 个，集合内二重循环 $128^2 \approx 1.6$ 万次，飞快。

## 实现要点

- $n$ 是 16 位数，超过 `int`，必须 `long long`，字面量加 `LL` 后缀。
- 约数用 `set` 存，既能去重又能 $O(\log n)$ 查 $c$ 是否存在。
- 化简技巧：遍历 $a$ 时只需 $a \le \sqrt n$，同时把 $n/a$ 也加入。

## 坑点

- **是有序三元组**：$1\times2\times2$ 和 $2\times1\times2$ 算两种，不要除以排列数。
- 三重循环直接枚举 $1 \sim \sqrt[3]{n}$ 太慢；枚举约数才是正解。
- 中间乘积 $a \times b$ 可能溢出 `int`，用 `long long`。

## 验证

```bash
g++ -std=c++20 -O2 -o sol sol.cpp && ./sol
# 2430
```

小数据自检：把 $n$ 换成 4，应输出 6。

## 文件

- `sol.cpp`
