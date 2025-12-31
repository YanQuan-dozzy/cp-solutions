# 1006 Tree Traversals - Hard Version · 残缺遍历序列还原二叉树

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1006 Tree Traversals - Hard Version（35 分） |
| 考点 | 递归回溯、前缀和判定、不唯一判定 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | 最坏 O(N⁴) 量级的回溯，N ≤ 100 时实测在 1 秒内 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=994805154321121280>（1006 Tree Traversals - Hard Version）
> 时限 400 ms / 内存 65536 KB；本题 35 分，作者 CHEN, Yue
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

Given the partial results of a binary tree's traversals in in-order, pre-order, and post-order. You are supposed to output the complete results and the level order traversal sequence of the corresponding tree.

### 输入格式

Each input file contains one test case. For each case, a positive integer $$N$$ ($$\le 100$$) is given in the first line. Then three lines follow, containing the incomplete in-order, pre-order and post-order traversal sequences, respectively. It is assumed that the tree nodes are numbered from 1 to $$N$$ and no number is given out of the range. A `-` represents a missing number.

### 输出格式

For each case, print in four lines the complete in-order, pre-order and post-order traversal sequences, together with the level order traversal sequence of the corresponding tree. The numbers must be separated by a space, and there must be no extra space at the beginning or the end of each line. If it is impossible to reconstruct the unique tree from the given information, simply print `Impossible`.

### 样例

**样例 1**

输入：
```text
9
3 - 2 1 7 9 - 4 6
9 - 5 3 2 1 - 6 4
3 1 - - 7 - 6 8 -
```

输出：
```text
3 5 2 1 7 9 8 4 6
9 7 5 3 2 1 8 6 4
3 1 2 5 7 4 6 8 9
9 7 8 5 6 3 2 4 1
```

**样例 2**

输入：
```text
3
- - -
- 1 -
1 - -
```

输出：
```text
Impossible
```

## 题意

给出同一棵二叉树的**残缺**中序、先序、后序序列（`-` 表示这一位缺失，结点编号 1..N 各出现一次），要求还原出唯一的一棵树并输出完整的中序、先序、后序与层序；若信息不足（有多棵树符合）或无解，输出 `Impossible`。

## 思路

仍然是「先序首元素 / 后序末元素是根，根把中序切成左右两段」的经典结构，但因为序列有缺口，必须**回溯枚举**：

* 对当前区间，根只能是 `先序首`、`后序末`，或中序里某个位置的值；三者若都已知还必须一致；
* 以中序位置 p 为根切开后，用「每个值在左段出现次数 + 在右段出现次数」判断左右子树的值集合是否相交（相交则这个切法非法），同时保证根值本身不出现在子区间；
* 递归左右子树，返回值区分「无解 / 多解 / 唯一解且自由位个数」。只要出现第二种合法切法，整棵树就**不唯一**；
* 全部区间都唯一时，剩下的自由位置只能是那个「从未出现过的编号」，直接补上。

## 实现要点

* 用 `pre[值][i] = 前 i 个位置中该值出现次数` 做 O(1) 的区间计数，否则判定会退化成 O(N) 导致超时；
* `-` 读入时要注意可能是 `-` 也可能是负数以外的符号，这里只当占位符处理；
* 「不唯一」的传播很关键：子树多解 ⇒ 整棵树多解，一旦发现第二种切法立即返回；
* 建树时要能和判定逻辑对上，否则会出现「判定唯一但建不出树」的情况；
* 补全自由位置后统一输出四种序列，层序用 BFS。

## 验证

官方样例 1：9 个结点的残缺三序 → 唯一还原，四种序列依次为 `3 5 2 1 7 9 8 4 6` / `9 7 5 3 2 1 8 6 4` / `3 1 2 5 7 4 6 8 9` / `9 7 8 5 6 3 2 4 1`；样例 2：`3 / - - - / - 1 - / 1 - -` → `Impossible`（2、3 的位置无法确定）。

## 文件

```
sol.cpp       C++17 题解
sol.c         C11 题解
sol.py        Python 3 题解
samples/official1.in / .out   官方样例 1
samples/official2.in / .out   官方样例 2
```
