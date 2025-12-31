# B · 格点

> 2021 省赛第二场 C/C++ A 组 · 结果填空 · ★★★ · 数学 / 枚举
> 洛谷 [P8750](https://www.luogu.com.cn/problem/P8750)
> （洛谷把本场 5 道填空合并成一道「填空问题」，提交时输入字母 `B` 输出本题答案）

## 题面

> 官方题面取自洛谷 [P8750](https://www.luogu.com.cn/problem/P8750)，原文照录。

#### 【问题描述】

如果一个点 $(x,y)$ 的两维坐标都是整数，即 $x \in \mathbb{Z}$ 且 $y \in \mathbb{Z}$，则称这个点为一个格点。

如果一个点 $(x,y)$ 的两维坐标都是正数，即 $x>0$ 且 $y>0$，则称这个点在第一象限。

请问在第一象限的格点中，有多少个点 $(x,y)$ 的两维坐标乘积不超过 $2021$ ，即 $x \cdot y \leq 2021$。

提示：建议使用计算机编程解决问题。

#### 【答案提交】

这是一道结果填空的题，你只需要算出结果后提交即可。本题的结果为一个整数，在提交答案时只填写这个整数，填写多余的内容将无法得分。

## 题意

统计满足 $x,y\in\mathbb Z^+$ 且 $x\cdot y\le2021$ 的有序点对 $(x,y)$ 的个数。

## 思路

固定 $x$，合法的 $y$ 只能是 $1,2,\dots,\lfloor2021/x\rfloor$，共 $\lfloor2021/x\rfloor$ 个，于是

$$\text{ans}=\sum_{x=1}^{2021}\left\lfloor\frac{2021}{x}\right\rfloor .$$

$x>2021$ 时 $\lfloor2021/x\rfloor=0$，所以枚举到 2021 就够，复杂度 $O(n)$。

**核对用的第二做法（对称双曲线法）**：只枚举到 $\lfloor\sqrt n\rfloor$，

$$\sum_{x=1}^{n}\left\lfloor\frac nx\right\rfloor
=2\sum_{x=1}^{\lfloor\sqrt n\rfloor}\left\lfloor\frac nx\right\rfloor-\lfloor\sqrt n\rfloor^2 .$$

$\lfloor\sqrt{2021}\rfloor=44$、$\sum_{x\le44}\lfloor2021/x\rfloor=8817$，故答案 $=2\times8817-44^2=17634-1936=15698$，
与 $O(n)$ 枚举完全一致。

## 实现要点

- 答案为 15698，`int` 就够；累加用 `long long` 只是保险习惯。
- 用整除 `n / x`，不要引入浮点（`floor(2021.0/x)` 在个别值上会有精度隐患）。

## 坑点

- 只数**第一象限**：$x,y\ge1$，不能把 $x=0$ 或 $y=0$ 的轴上的点算进去。
- 条件是不超过，即 $\le$，所以 $1\times2021$、$43\times47$、$2021\times1$ 这些边界都要计。
- 用对称公式时别漏减中间的 $\lfloor\sqrt n\rfloor^2$ 方块，否则那块被算两次。

## 验证

```bash
g++ -std=c++17 -O2 -o sol sol.cpp
./sol
# 15698
```

两种做法（逐个 $x$ 枚举 / 对称双曲线公式）都得 **15698**，互相印证。
本题无官方样例（洛谷 P8750 样例为「无」），故以双算法一致为准。

## OJ 实测

- 蓝桥云课 OJ：**100% 通过**
- 实测对象：题号 `2367` 的 C++ 实现（`sol.cpp`）；结论按题记，同一题在其他组别目录的副本不重复提交。

## 文件

- `sol.cpp`
