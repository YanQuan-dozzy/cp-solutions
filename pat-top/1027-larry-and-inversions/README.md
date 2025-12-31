# 1027 Larry and Inversions · 反转子数组后的逆序对

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1027 Larry and Inversions（35 分） |
| 考点 | 逆序对、二维前缀和、增量计算 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(n²)，n ≤ 1000 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1071784623285268480>（1027 Larry and Inversions）
> 时限 400 ms / 内存 65536 KB；本题 35 分，作者 曹鹏
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Larry just studied the algorithm to count number of inversions. He's very interested in it. He's considering another problem: Given a permutation of integers from 1 to $$n$$, how many inversions it has if we reverse one of its subarray?

Formally speaking, given an integer array $$a$$ (indices are from 0 to $$n-1$$) which contains a permutation of integers from 1 to $$n$$, two elements $$a[i]$$ and $$a[j]$$ form an **inversion** if $$a[i] > a[j]$$ and $$i < j$$.  Your job is to count, for each pair of $$0 \le i \le j < n$$, the number of inversions if we reverse the subarray from $$a[i]$$ to $$a[j]$$.

### 输入格式

Each input file contains one test case. Each case consists of a positive integer $$n$$ ($$\le 1,000$$) in the first line, and a permutation of integers from 1 to $$n$$ in the second line.  The numbers in a line are separated by a single space.

### 输出格式

For each test case, output $$n(n + 1) / 2$$ integers in a single line. The results are for reversing subarray indicating by all possible pairs of indices $$0 \le i \le j < n$$ in $$i$$-major order -- that is, the first $$n$$ results are for the reverse of subarrary [0..0], [0..1], ...[0..$$n - 1$$]; the next $$n - 1$$ results are for the reverse of subarry [1..1], [1..2],..., [1..$$n - 1$$] and so on.

All the numbers in a line must be separated by a single space, with no extra space at the beginning or the end of the line.

### 样例

输入：
```text
3
2 1 3
```

输出：
```text
1 0 2 1 2 1
```

## 题意

给定 1..n 的排列，对每一对 `0 ≤ i ≤ j < n`，输出「把 a[i..j] 反转之后整个数组的逆序对个数」，按 i 为主序、j 为次序输出共 n(n+1)/2 个答案。

## 思路

反转只影响段内的数对：段内原来的逆序对会**全部变成顺序对**，段内的顺序对全部变成逆序对；段外的数对不受影响。于是

> 答案 = 总逆序对 − inv(i,j) + (C(len,2) − inv(i,j))

其中 `inv(i,j)` 是段内逆序对数。预处理 `inv[i][j]`：固定右端点 j 向左扫，累加「比 a[j] 大的元素个数」，再叠加 `inv[i][j-1]`，总复杂度 O(n²)。

## 实现要点

* 判据是「段内逆序对翻转」，段外不变；
* `inv[i][j]` 要 O(1) 查询，预处理必须 O(n²) 而不是 O(n³)；
* `i == j` 时反转等于不变，答案就是总逆序对；
* 输出顺序是 i 主序、j 次序，共 n(n+1)/2 个数。

## 验证

官方样例 `2 1 3` → `1 0 2 1 2 1`；与暴力「真的反转再数逆序对」在 n ≤ 8 的随机排列上对拍一致。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.042 s / 7.7 MB，提交号 `2127593686722838528`。
