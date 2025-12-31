# E · 交互

> 2025 省赛第二场 C/C++ A 组 · 编程 · ★★★★★ · 洛谷 [P12348](https://www.luogu.com.cn/problem/P12348)
> 组别：C/C++ A 组

## 题面

> 官方题面取自洛谷 [P12348](https://www.luogu.com.cn/problem/P12348)，原文照录。

小蓝正在做一道交互题。有一个未知的下标从 $1$ 到 $m$ 的数组 $a$，小蓝每次可以进行一次询问 $(l, r, p, q)$，然后交互程序会返回 $ans$ 满足 $\min\limits_{l \leq x \leq r} a[x] - \max\limits_{p \leq y \leq q} a[y] \geq ans$。但小蓝很快就发现，因为 $ans$ 并不是精确的值，所以他永远也无法得到实际的数组元素的值。

给定小蓝的几次询问和交互程序的返回值，请你帮他求出 $\max\limits_{1 \leq x \leq m} a[x] - \min\limits_{1 \leq y \leq m} a[y]$ 的可能的最小值。

## 题意

已知 $n$ 组询问 $(l_i,r_i,p_i,q_i)$ 和返回值 $ans_i$，交互程序保证存在数组 $a[1..m]$ 使
$$\min_{l_i\le x\le r_i}a_x-\max_{p_i\le y\le q_i}a_y\ \ge\ ans_i .$$
求 $\max a-\min a$ 所有可行方案中的最小值；约束互相矛盾（无合法数组）时输出 `No Solution`。
数据范围：$n\le500$，$m\le10^4$，$|ans_i|\le10^5$，$q_i-p_i<100$，$r_i-l_i<100$。

## 思路

**第一步：把「min 减 max」展开。** 对区间内的最值来说，
$$\min_{x\in[l,r]}a_x-\max_{y\in[p,q]}a_y\ \ge\ ans\quad\Longleftrightarrow\quad \forall x\in[l,r],\ \forall y\in[p,q]:\ a_x\ \ge\ a_y+ans .$$
这是**差分约束**（取 $a_x-a_y\ge w$，即最长路形式）。

**第二步：最小极差 = 最长路的高度的最大值。** 把每个位置看作点、每条约束看作有向边 $y\xrightarrow{ans}x$。
若某点 $u$ 到某点 $v$ 存在权为 $W$ 的路径，则任何可行解都满足 $a_v-a_u\ge W$，于是极差 $\ge W$。
反过来，取「所有点初值为 0」跑最长路得到的 $dist$（相当于加一个向所有点连权 0 边的超级源），
它本身就是最小可行解：满足所有约束、且最小值恒为 0（$dist_u\ge$ 空路径 0）。故
$$\text{ans}=\max_{u}dist_u .$$
若存在**正权环**，最长路发散，说明约束矛盾 → `No Solution`。

**第三步：压缩边。** 一个询问直接连出 $(r-l+1)(q-p+1)$ 条边，最多 $10^4$/询问、总 $5\times10^6$ 条，太重。
引入辅助点 $U$：
$$y\xrightarrow{ans}U\ (\forall y\in[p,q]),\qquad U\xrightarrow{0}x\ (\forall x\in[l,r]),$$
让 $dist_U=\max_y(a_y+ans)$ 再零权下发，边数降到 $(q-p+1)+(r-l+1)\le200$/询问，总边数 $10^5$ 以内；路径信息完全不丢。
辅助点的值不会超过区间内某位置的值（$U$ 有零权出边指向 $[l,r]$），所以最大值一定取在位置上。

复杂度：建图 $O(200n)$；最长路用 SPFA（松弛次数超过点数 $V=m+n$ 即判正环）。

## 实现要点

- 位置编号 $0..m-1$，第 $i$ 组询问的辅助点编号 $m+i$，共 $V=m+n\le10500$。
- 所有 `dist` 初始化为 0 并**全部入队**（等价超级源连权 0 边），这一步同时把「最大值取 0 也合法」考虑进来。
- 正环判据用「某点被松弛 $>V$ 次」；松弛次数超过边数上限即可提前退出。
- 输出前只取位置 $0..m-1$ 的 `dist` 最大值。
- `ans_i` 可正可负：最长路允许负权边（负环无所谓，只有**正环**才无解）。

## 坑点

- **无解判据是「正环」而不是「有环」**：权 0 或负的环完全合法（对应「所有数相等」也满足的约束）。
- 答案可以是 0：所有询问的 $ans\le0$ 时全取同一个数即可，别把 0 当成异常值。
- 样例 1 的 4 来自「$a_1\ge a_2+2$ 且 $a_2\ge a_3+2$」的链式传递，只把区间端点拿出来建边会漏掉中间的传递关系。
- 辅助点不能省：直接把每个 $x$ 与每个 $y$ 连边，$5\times10^6$ 条边在 1 s 内非常危险。
- `ans_i` 用 `int` 读没问题，但 `dist` 会累加（最长路最多 $V$ 条边，$10^5\times10^5=10^{10}$），必须用 `long long`。

## 验证

```bash
g++ -std=c++17 -O2 -o sol sol.cpp
./sol < samples/official1.in   # 4
./sol < samples/official2.in   # No Solution
```

官方样例 2/2 通过（`python .tmp_lanqiao/check.py lanqiao/provincial/cpp-a/2025-2` 实测）。

另与暴力对拍：暴力把每个询问展开成完全二部边（$x$ 与 $y$ 两两连边），再用 $m$ 轮 Bellman-Ford 求最长路与正环；
随机 $m\le6$、$n\le3$、$ans_i\in[-3,3]$ 的 20000 组数据（覆盖无解、答案为 0、链式传递等情况）输出完全一致。

## 文件

- `sol.cpp`
- `samples/official1.in` / `.out`、`samples/official2.in` / `.out`
