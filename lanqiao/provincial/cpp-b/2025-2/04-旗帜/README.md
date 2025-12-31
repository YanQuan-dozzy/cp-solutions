# D · 旗帜

> 2025 省赛第二场 C/C++ B 组 · 编程 · ★★ · 洛谷 [P12340](https://www.luogu.com.cn/problem/P12340)
> 组别：C/C++ A 组 · C/C++ B 组 · Python B 组
> 同题也出现在：C/C++ A 组、Python B 组

## 题面

> 官方题面取自洛谷 [P12340](https://www.luogu.com.cn/problem/P12340)，原文照录。

小蓝要画一个 LANQIAO 图形，并把这个图形做成一个旗帜。图形的形状为一个 $h \times w$ 的矩形，其中 $h$ 表示图形的高，$w$ 表示图形的宽。当 $h = 5, w = 10$ 时，图形如下所示：

```
LANQIAOLAN
ANQIAOLANQ
NQIAOLANQI
QIAOLANQIA
IAOLANQIAO
```

图形的规律是：第一行用 `LANQIAO` 重复填入，第二行开始，每行向左移动一个字符，用 `LANQIAO` 重复填入。

小蓝需要把图形中的每个字母都剪出来，以粘贴到旗帜上，他想知道，给定图形的高和宽，图形中有多少个 `A`。

## 题意

$h\times w$ 的字符阵，第 $r$ 行（$r$ 从 0 起）的第 $c$ 列是 `LANQIAO` 的第 $(c+r)\bmod 7$ 个字符，数其中 `A` 的个数。

## 思路

`LANQIAO` 周期为 7，`A` 出现在下标 **1 和 5**。

第 $r$ 行整体左移 $r$ 个字符，等价于第 $r$ 行第 $c$ 列取 `LANQIAO[(c+r) mod 7]`。因此这一行里 `A` 的列号满足

$$c\equiv 1-r \pmod 7 \quad\text{或}\quad c\equiv 5-r\pmod 7$$

对一个同余类 $c\equiv t\pmod 7$（$0\le t<7$），落在 $[0,w)$ 内的个数是

$$\text{cnt}(t)=\begin{cases}0,& t\ge w\\ \left\lfloor\dfrac{w-1-t}{7}\right\rfloor+1,& t<w\end{cases}$$

一行内的 `A` 数就是 $\text{cnt}(t_1)+\text{cnt}(t_5)$。

又因为 $t$ 只依赖 $r\bmod 7$，**连续 7 行构成一个周期**：算出 $r=0..6$ 的行和 $S$，则

$$\text{ans}=\Big\lfloor\frac{h}{7}\Big\rfloor\cdot S+\sum_{r=0}^{(h\bmod 7)-1}\text{rowA}(r)$$

样例（$h=5,w=10$）：各行 `A` 数为 $3,3,2,3,3$，合计 14。

复杂度 $O(1)$（只算固定的 7 行加最多 6 行），不依赖 $h,w$ 的大小。

## 实现要点

- `rowA(r, w)`：对目标下标 `target ∈ {1, 5}`，首个合格列 `t = ((target - r) % 7 + 7) % 7`，若 `t < w` 则个数为 `(w - t + 6) / 7`（即 `(w-1-t)/7 + 1`），否则为 0。
- 用 `h / 7` 与 `h % 7` 做整周期跳，`h`、`w`、答案都用 `long long`。
- 样例中 `LANQIAO` 的 `A` 位置直接数下标即可，别用 `string::find` 只找第一个。

## 坑点

- **「每行向左移动一个字符」的方向**：第 $r$ 行第 0 列是 `LANQIAO[r mod 7]`（第 5 行首字符是 `I`），搞反方向就整体错位。
- `A` 在一个周期里出现 **两次**（下标 1 和 5），只按一次统计会少一半。
- 一行的 `A` 数不只看前 7 列：样例第 4 行 `QIAOLANQIA` 的 `A` 在 2、5、9 三个位置，只看前 7 列会数成 2。
- $h,w$ 可能远大于 7，逐格枚举 $O(hw)$ 会超时，必须用 7 行周期。

## 验证

```bash
g++ -std=c++17 -O2 -o sol sol.cpp
./sol < samples/official1.in
# 14（与 official1.out 一致）
```

官方样例 1/1 通过：$5\ 10\Rightarrow14$。

`python .tmp_lanqiao/check.py lanqiao/provincial/cpp-b/2025-2` 中本目录报 `cpp` 通过（PASS）。

另与「按题意逐格生成字符阵再数 `A`」的暴力对拍：$h,w\in[1,39]$ 共 1521 组全部一致。

## 文件

- `sol.cpp`
- `samples/official1.in` / `.out`
