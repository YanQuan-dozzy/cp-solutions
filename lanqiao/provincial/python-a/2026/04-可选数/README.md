# D · 可选数

> 2026 省赛 Python A 组 · 编程 · ★★★★★ · 质因数分解 / 最小公倍数
> 洛谷 [P16285](https://www.luogu.com.cn/problem/P16285)
> 验证：官方样例 2/2 通过，随机对拍通过

## 题面

> 官方题面取自蓝桥云课 [《第十七届蓝桥杯大赛软件赛省赛Python 大学 A 组》第 4 题（D 题）](https://www.lanqiao.cn/paper/7764/problem/21600/)，原文照录。

#### 问题描述

给定 $N$ 个正整数 $A_1, A_2, \dots, A_N$ 和一个目标整数 $K$。

如果一个正整数 $X$ 同时是 $A_1, A_2, \dots, A_N$ 的公倍数，则我们称 $X$ 为一个可选数。

现在，你需要找到一个最小的正整数 $P$，使得对于任意一个可选数 $X$，$\mathrm{lcm}(X, P)$（$X$ 和 $P$ 的最小公倍数）都能被 $K$ 整除。

#### 输入格式

第一行包含两个整数 $N$ 和 $K$。

第二行包含 $N$ 个整数 $A_1, A_2, \dots, A_N$。

#### 输出格式

输出一个整数，表示满足条件的最小正整数 $P$。

#### 样例输入 1

```text
3 12
6 4 9
```

#### 样例输出 1

```text
1
```

#### 样例输入 2

```text
2 10
4 6
```

#### 样例输出 2

```text
5
```

#### 评测数据规模与约定

对于 $20$% 的评测用例，$1 \le N \le 20$，$1 \le K, A_i \le 10^6$。

对于所有的评测用例，$1 \le N \le 2 \times 10^5$，$1 \le K, A_i \le 10^{9}$。

## 思路

设 $L=\mathrm{lcm}(A_1,\dots,A_N)$。可选数 $X$ 恰好是 $L$ 的倍数，且 $\mathrm{lcm}(L,P)\mid\mathrm{lcm}(X,P)$，所以条件等价于 $\mathrm{lcm}(L,P)$ 被 $K$ 整除——只要 $K\mid\mathrm{lcm}(L,P)$ 成立，所有 $X$ 都成立。

逐素因子看：$K=\prod p^{e_p}$，需要 $v_p(\mathrm{lcm}(L,P))=\max(v_p(L),v_p(P))\ge e_p$。
而 $v_p(L)=\max_i v_p(A_i)$（记为 $a_p$）。若 $a_p\ge e_p$，则 $P$ 里不必含 $p$；否则 $P$ 至少含 $p^{e_p}$。
各素因子的要求互相独立，所以最小
$$P=\prod_{p:\ a_p<e_p} p^{e_p}.$$
注意 $P$ 一定整除 $K$，故 $P\le K\le10^9$，无需处理超大数。
复杂度 $O(\sqrt K+N\cdot\omega(K)\log)$，$\omega(K)\le9$。

## 实现要点

- 只对 $K$ 试除到 $\sqrt K$（$\le31623$），依次拿出 $p^e$。
- 对每个 $p^e$，只要在 $A$ 里找一个 $v_p$ 已经 $\ge e$ 的数就可以提前结束这一轮（其余数不必再看）。
- 试除结束后若 $K$ 仍 $>1$，剩下的必是**指数为 1** 的素因子，只要判断有没有 $A_i$ 被它整除。
- 用 Python 的 `for ... else` 表达「一个都没有」的情形更简洁。

## 坑点

- 不能直接求 $L$（$L$ 可能大到天文数字），只能逐素因子比较指数。
- 比较的是「$\max_i v_p(A_i)$ 与 $e_p$」，而不是「$K\mid L$」——只关心每个素数幂是否够。
- $K=1$ 时答案是 $1$（此时任何 $P$ 都行，最小为 1），代码要能自然退化成 $1$。
- 试除循环里 `p` 的步进是 `2,3,5,7,...`，注意第一轮之后每次 +2。

## 验证

```bash
python sol.py < samples/official1.in
# 1
python sol.py < samples/official2.in
# 5
```

两个官方样例通过；另外生成 400 组 $N\le4$、$A_i\le20$、$K\le60$ 的随机数据，与「求出 $L$ 后从 $P=1$ 起逐个检查 $\mathrm{lcm}(L,P)\bmod K=0$」的暴力对拍，结果全部一致。

## 文件

- `sol.py`
- `samples/official1.in` / `.out`
- `samples/official2.in` / `.out`
