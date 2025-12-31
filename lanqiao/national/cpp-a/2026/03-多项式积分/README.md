# C · 多项式积分

> 2026 国赛 C/C++ A 组 · 编程 · ★★★ · 洛谷 [P16785](https://www.luogu.com.cn/problem/P16785)
> 组别：C/C++ A 组

## 题面

> 官方题面取自洛谷 [P16785](https://www.luogu.com.cn/problem/P16785)，原文照录。

小蓝正在学习微积分。今天他的作业是求一个关于 $x$ 的多项式的不定积分，请你帮他完成这个任务。

给定一个关于 $x$ 的多项式，请输出它的一个不定积分结果。积分常数不需要输出。

## 题意

读入一个按次数从高到低排列、系数为整数的多项式，逐项求不定积分（不写积分常数），按次数从高到低输出。

## 思路

逐项处理：项 $c x^e$ 的积分结果为 $\dfrac{c}{e+1}x^{e+1}$，常数项（$e=0$）积分后变为一次项 $cx$。
系数分数用 $\gcd(|c|, e+1)$ 约分化简，分母恒为正，负号放在分子上。

## 实现要点

- 按 `+`/`-` 切分项；项内无 `x` 即为常数项，否则解析系数（省略时为 $1$）与次数（无 `^` 时为 $1$）。
- 输出系数：分母为 $1$ 时省略分数线；化简后绝对值为 $1$ 时省略数字 $1$；次数为 $1$ 输出 `x`，否则输出 `x^次数`。
- 首项为负才输出 `-`，非首项正系数前补 `+`、负系数前补 `-`。

## 坑点

- 异号分数：负号归分子，分母保持为正。
- 积分后次数至少为 $1$，不会出现常数项。
- 系数、次数绝对值不超过 $10^8$，用 `long long` 避免中间溢出。

## 验证

```bash
g++ -O2 -std=c++17 -Wl,--stack,268435456 -o sol.exe sol.cpp
./sol.exe < samples/official1.in   # 2/3x^6-x^4+2x
./sol.exe < samples/official2.in   # -100/101x^101+35x^3
./sol.exe < samples/official3.in   # 7x
./sol.exe < samples/official4.in   # 1/2x^2-x
```

官方样例 4/4 通过（四组输出与 `official*.out` 逐行一致）。

## 文件

- `sol.cpp`
- `samples/official1.in` / `.out`
- `samples/official2.in` / `.out`
- `samples/official3.in` / `.out`
- `samples/official4.in` / `.out`
