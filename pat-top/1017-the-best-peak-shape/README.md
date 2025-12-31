# 1017 The Best Peak Shape · 最佳峰形

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1017 The Best Peak Shape（35 分） |
| 考点 | LIS / LDS、二分、对称性打破平局 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(N log N)，N ≤ 10⁴ |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805150479138816>（1017 The Best Peak Shape）
> 时限 2000 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

In many research areas, one important target of analyzing data is to find the best "peak shape" out of a huge amount of raw data full of noises. A "peak shape" of length $$L$$ is an ordered sequence of $$L$$ numbers { $$D_1$$, $$\cdots$$, $$D_L$$ } satisfying that there exists an index $$i$$ ($$1 < i < L$$) such that $$D_1 < \cdots < D_{i-1} < D_i > D_{i+1} > \cdots > D_L$$.

Now given $$N$$ input numbers ordered by their indices, you may remove some of them to keep the rest of the numbers in a peak shape. The best peak shape is the longest sub-sequence that forms a peak shape. If there is a tie, then the most symmetric (meaning that the difference of the lengths of the increasing and the decreasing sub-sequences is minimized) one will be chosen.

### 输入格式

Each input file contains one test case. For each case, the first line gives an integer $$N$$ ($$3 \le N \le 10^4$$). Then $$N$$ integers are given in the next line, separated by spaces. All the integers are in $$[-10000, 10000]$$.

### 输出格式

For each case, print in a line the length of the best peak shape, the index (starts from 1) and the value of the peak number. If the solution does not exist, simply print "No peak shape" in a line. The judge's input guarantees the uniqueness of the output.

### 样例

**样例 1**

输入：
```text
20
1 3 0 8 5 -2 29 20 20 4 10 4 7 25 18 6 17 16 2 -1
```

输出：
```text
10 14 25
```

**样例 2**

输入：
```text
5
-1 3 8 10 20
```

输出：
```text
No peak shape
```

## 题意

在给定序列里删掉若干元素，保留一个「峰形」子序列：先严格递增到峰，再严格递减。要求最长；长度相同时取**左右两段长度差绝对值最小**（最对称）的；题目保证输出唯一。输出长度、峰的下标（从 1 起）和峰的值。

## 思路

对每个位置 i 预处理 `up[i]`（以 i 结尾的严格上升子序列长度）和 `down[i]`（以 i 开头的严格下降子序列长度），都用「贪心 + 二分」求 LIS/LDS 的经典 O(N log N) 做法。

峰必须是严格峰，所以 i 处能形成峰形的长度是 `up[i] + down[i] - 1`，且要求 `up[i] ≥ 2` 且 `down[i] ≥ 2`。在所有满足条件的位置里按「长度最大 → |up-down| 最小」挑选。

## 实现要点

* 必须严格增减，二分要用 `lower_bound`（上升）/ 对相反数做同样的处理（下降）；
* 两侧长度都要 ≥ 2，否则不构成峰；
* `down[i]` 由右往左扫得到，等价于对 `-a[i]` 求上升；
* 题目保证唯一，不需要额外的字典序规则。

## 验证

官方样例 1：20 个数 → `10 14 25`；样例 2：单调上升 5 个数 → `No peak shape`。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.005 s / 0.8 MB，提交号 `2127593241266786304`。
