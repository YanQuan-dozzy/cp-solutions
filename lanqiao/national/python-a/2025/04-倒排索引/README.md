# D · 倒排索引
> 2025 国赛 Python A 组 · 编程 · ★★★ · 洛谷 [P12871](https://www.luogu.com.cn/problem/P12871)
> 验证：官方样例 1/1 通过

## 题面

> 官方题面取自蓝桥云课 [《第十六届蓝桥杯大赛软件赛国赛Python 大学 A 组》第 4 题（D 题）](https://www.lanqiao.cn/paper/7594/problem/21222/)，原文照录。

#### 问题描述

在信息检索系统中，倒排索引是一种常用的数据结构，用于快速查找包含特定词语的文档集合。为了增强搜索的灵活性，我们引入了 N-Gram 分词算法，参数 $[min, max]$，表示分别按照长度 $min, min+1, \cdots, max$ 对单词进行滑动窗口截取。例如对于 $[3,5]$ 的 N-Gram，会将单词 `langb` 分割为 `[lan, anq, nqb, lang, anqb, lanqb]` 的索引序列，如果文档长度小于 $min$，那么索引序列只包含文档本身。

给定 $n$ 个文档，对于第 $i$ 个文档 $d_i$，利用上述的 N-Gram 算法为其生成一组索引序列 $L_i$。对于查询词 $q$，也对其应用 N-Gram 为其生成一个索引序列 $P$，如果序列 $P$ 中的某个单词出现在序列 $L_i$ 中，那么就认为查询词和文档 $d_i$ 匹配成功。

请统计查询词 $q$ 能与多少个文档匹配成功。

#### 输入格式

输入的第一行包含三个正整数 $n, min, max$，相邻整数之间使用一个空格分隔。

接下来 $n$ 行，每行包含一个字符串，其中第 $i$ 行的字符串表示文档 $d_i$。

接下来一行包含一个字符串，表示查询词 $q$。

#### 输出格式

输出一行包含一个整数表示答案。

#### 样例输入

```
3 3 4
angel
ac
angle
lang
```

#### 样例输出

```
2
```

#### 样例说明

文档分词结果如下：

*   `angel`: `[ang, nge, gel, ange, ngel]`
*   `ac`: `[ac]`
*   `angle`: `[ang, ngl, gle, angl, ngle]`

查询词分词结果如下：

*   `lang`: `[lan, ang, lang]`

`angel` 和 `angle` 的分词中都包含 `ang`，所以答案为 2。

#### 评测用例规模与约定

设 $|s|$ 表示字符串 $s$ 的长度。

对于 50% 的评测用例，$1 \leqslant n \leqslant 100$；

对于所有评测用例，$1 \leqslant n \leqslant 10^3$，$1 \leqslant min \leqslant max \leqslant 20$，$1 \leqslant |d_i|, |q| \leqslant 20$，$d_i$ 和 $q$ 都只包含小写英文字母。

## 思路

对每个文档和查询词分别生成 N-Gram 子串集合：长度取 $min,min+1,\dots,max$，在原词上滑动窗口截取。查询集合与某文档集合存在交集，即认为该文档匹配成功，统计匹配文档数。规模 $n\le 10^3$、串长与 $max$ 均不超过 20，复杂度 $O(n\cdot |s|\cdot max)$ 可过。

## 实现要点

- 封装 `ngrams(word, lo, hi)` 返回子串 `set`；文档长度小于 `lo` 时按题意索引序列只包含文档本身。
- 先构造查询集合，再逐文档求交集 `if ngrams(d, lo, hi) & q_set`。
- 子串切片右端点为 `len(word) - length + 1`。

## 坑点

- 长度小于 `min` 的文档不能切窗口，索引就是原词，否则会漏匹配。
- 匹配条件是“查询序列中某个词出现在文档序列中”，双向有交集即可，不要求整词包含。
- 同一文档内重复子串用集合去重，不影响是否匹配的判定。

## 验证

运行 `python .tmp_lanqiao/check_py.py lanqiao/national/python-a/2025`，`04-倒排索引` 的 `official1.in` 输出 `2`（`angel`、`angle` 含 `ang`），与官方样例一致，1/1 通过。

## 文件

- `sol.py`
- `samples/official1.in` / `.out`
