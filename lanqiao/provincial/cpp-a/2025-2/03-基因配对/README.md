# C · 基因配对

> 2025 省赛第二场 C/C++ A 组 · 编程 · ★★★ · 洛谷 [P12346](https://www.luogu.com.cn/problem/P12346)
> 组别：C/C++ A 组

## 题面

> 官方题面取自洛谷 [P12346](https://www.luogu.com.cn/problem/P12346)，原文照录。

小蓝发现了一种奇特的生物，它的遗传信息可以表示为一个长度为 $n$ 的 $01$ 串 $s = s_0s_1 \cdots s_{n-1}$，其中的任意一段子串 $s_{l, r} = s_l s_{l+1} \cdots s_r$ 则可以构成一个基因。

我们称遗传信息的某两个位置相反，是指这两个位置上的字符不相同（即其中一个为 0，另一个为 1）。

小蓝想知道，有多少对不相交的相同长度的基因正好相反，即有多少对 $[(a, b), (c, d)]$ 满足 $0 \leq a \leq b < c \leq d < n$ 且子串 $s_{a, b}$ 和子串 $s_{c, d}$ 的每个位置恰好相反。

## 题意

统计四元组 $([a,b],[c,d])$ 的个数，要求 $0\le a\le b<c\le d<n$（两段不相交、前段在前），
两段长度相同且**逐位相反**（同一位一个 0 一个 1）。

## 思路

把两段的起点固定为 $i=a$、$j=c$（$i<j$），长度记为 $L$。$L$ 需要同时满足两条：

1. $L\le \mathrm{lcp}(i,j)$，其中 $\mathrm{lcp}(i,j)$ 是 $s[i..]$ 与「$s[j..]$ 逐位取反」的最长公共前缀长度；
2. $L\le j-i$，这样第二段起点 $j$ 不小于第一段末尾 $b=i+L-1$ 的下一位，两段才不相交。

所以以 $(i,j)$ 为起点对时，合法长度恰好有 $\min(\mathrm{lcp}(i,j),\ j-i)$ 个，答案为
$$\text{ans}=\sum_{0\le i<j<n}\min\big(\mathrm{lcp}(i,j),\ j-i\big).$$

$\mathrm{lcp}$ 用 DP 递推（"逐位相反"正好是 $s_i\ne s_j$）：
$$\mathrm{lcp}(i,j)=\begin{cases}\mathrm{lcp}(i+1,j+1)+1, & s_i\ne s_j,\\[2pt] 0, & s_i=s_j.\end{cases}$$

$i$、$j$ 都从大到小枚举，时间 $O(n^2)$；递推只用相邻两行，空间 $O(n)$。$n\le1000$，$10^6$ 次转移，绰绰有余。

## 实现要点

- 用两个 `vector<int>` 滚动：`cur` 是第 $i$ 行、`nxt` 是第 $i+1$ 行，算完 `swap`。
- 下标越界位（$j+1=n$）补 0，所以数组开 $n+1$ 起步。
- 内层只对 $j>i$ 累加答案，$j-i$ 就是「两段不重叠」的长度上限。
- 答案用 `long long`：$n=1000$ 时约有 $\Theta(n^3/6)\approx1.7\times10^8$ 量级的候选长度，虽然样例规模下不会超 `int`，统一用 `long long` 更稳。

## 坑点

- 长度上限必须取 $\min(\mathrm{lcp},\ j-i)$：漏掉 $j-i$ 会把互相重叠的两段也算进去，答案偏大。
- DP 依赖 $(i+1,j+1)$，$i$、$j$ 都要**倒序**枚举；顺序枚举会拿到未计算的值。
- 长度 $L=1$ 的两段也算（样例里就有 6 对单字符），从 $L\ge2$ 开始数会漏。
- `s_i != s_j` 是「相反」的判据；这里不需要构造取反串，直接在递推里比较原串即可。

## 验证

```bash
g++ -std=c++17 -O2 -o sol sol.cpp
./sol < samples/official1.in
# 8（与 official1.out 一致）
```

官方样例 1/1 通过（`python .tmp_lanqiao/check.py lanqiao/provincial/cpp-a/2025-2` 实测）。

另与 $O(n^3)$ 暴力（枚举 $a,b,c$ 后逐位比较）对拍：长度 $1\sim11$ 的**所有** 01 串逐一比对，结果全部一致。

## 文件

- `sol.cpp`
- `samples/official1.in` / `.out`
