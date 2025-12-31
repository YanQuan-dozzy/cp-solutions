# 1035 Color the Tree · 能否染成红黑树

| 项目 | 内容 |
| --- | --- |
| 题集 | PAT (Top Level) Practice |
| 题号 | 1035 Color the Tree（35 分） |
| 考点 | BST 还原、树形 DP、黑高集合 |
| 代码 | `sol.cpp`（C++17） |
| 复杂度 | O(N²)（黑高用位掩码合并），N ≤ 30 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805148990160896/exam/problems/type/7?problemSetProblemId=1697152161245261826>（1035 Color the Tree）
> 时限 400 ms / 内存 65536 KB；本题 35 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

There is a kind of balanced binary search tree named **red-black tree** in the data structure. It has the following 5 properties:

- (1) Every node is either red or black.
- (2) The root is black.
- (3) Every leaf (NULL) is black.
- (4) If a node is red, then both its children are black.
- (5) For each node, all simple paths from the node to descendant leaves contain the same number of black nodes.

For example, the tree in Figure 1 is a red-black tree, while the ones in Figure 2 and 3 are not.

|![rbf1.jpg](~/eff80bd4-c833-4818-9786-81680d1b304a.jpg)|![rbf2.jpg](~/b11184df-eaab-451c-b7d4-7fc1dc82b028.jpg)|![rbf3.jpg](~/625c532b-22fc-47b9-80ea-0537cf00d922.jpg)|
|:------:|:------:|:------:|
|Figure 1|Figure 2|Figure 3|

For each given binary search tree, you are supposed to tell if it is possible to color the nodes and turn it into a legal red-black tree.

### 输入格式

Each input file contains several test cases.  The first line gives a positive integer K ($$\le$$10) which is the total number of cases.  For each case, the first line gives a positive integer N ($$\le$$30), the total number of nodes in the binary search tree.  The second line gives the postorder traversal sequence of the tree.  All the numbers in a line are separated by a space.

### 输出格式

For each test case, print in a line `Yes` if the given tree can be turned into a legal red-black tree, or `No` if not.

### 样例

输入：
```text
3
9
1 4 5 2 8 15 14 11 7
9
1 4 5 8 7 2 15 14 11
8
6 5 8 7 11 17 15 10
```

输出：
```text
Yes
No
Yes
```

## 题意

给定一棵二叉搜索树的**后序**序列，问能否把结点染成红/黑，使它成为合法的红黑树（根黑、红结点的孩子都黑、所有路径黑结点数相同、叶子 NULL 视为黑）。

## 思路

先从后序还原 BST：最后一个元素是根，前面的序列按「小于根 / 大于根」切成左右两棵子树，递归即可（同时可以顺便校验它确实是 BST）。

然后自底向上做染色可行性 DP，用位掩码表示「可能的黑高集合」（黑高 = 到 NULL 路径上的黑结点数，含 NULL、含自己若为黑）：

* `B[u]`：u 染黑时可行的黑高集合 —— 两个孩子黑高必须相同，`B[u] = (anyL ∩ anyR) << 1`；
* `R[u]`：u 染红时 —— 两个孩子必须都是黑且黑高相同，`R[u] = blackL ∩ blackR`。

NULL 视为黑色、黑高 1。最后只要 `B[root]` 非空就是 `Yes`。

## 实现要点

* NULL 叶子要按「黑、黑高 1」处理，是递推的边界；
* 红结点的孩子必须黑，所以红的情况只能用 `B[child]` 而不能用 `B|R`；
* 黑结点允许孩子黑或红，只要黑高一致；
* 还原 BST 时要检查右子树里不能出现比根小的值。

## 验证

官方样例三个用例 → `Yes / No / Yes`。

## 文件

```
sol.cpp       C++17 题解
samples/official1.in / .out   官方样例
```

> PTA 在线判题实测（编译器 **g++ / GXX**）：**ACCEPTED，35/35**，0.002 s / 0.5 MB，提交号 `2127594077220933632`。
