# L3-002 特殊堆栈

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L3-002 |
| 考点 | 栈、树状数组求第 k 小 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3）、`sol_opt.cpp`（深度优化版，约 19×） |
| 复杂度 | O(log V) 每次操作，V = 10^5 |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=994805053695574016>（L3-002 特殊堆栈）
> 时限 400 ms / 内存 65536 KB；本题 30 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

堆栈是一种经典的后进先出的线性结构，相关的操作主要有“入栈”（在堆栈顶插入一个元素）和“出栈”（将栈顶元素返回并从堆栈中删除）。本题要求你实现另一个附加的操作：“取中值”——即返回所有堆栈中元素键值的中值。给定 N 个元素，如果 N 是偶数，则中值定义为第 N/2 小元；若是奇数，则为第 (N+1)/2 小元。

### 输入格式

输入的第一行是正整数 N（≤ 10⁵）。随后 N 行，每行给出一句指令，为以下 3 种之一：

```
Push key
Pop
PeekMedian
```


其中 `key` 是不超过 10⁵ 的正整数；`Push` 表示“入栈”；`Pop` 表示“出栈”；`PeekMedian` 表示“取中值”。

### 输出格式

对每个 `Push` 操作，将 `key` 插入堆栈，无需输出；对每个 `Pop` 或 `PeekMedian` 操作，在一行中输出相应的返回值。若操作非法，则对应输出 `Invalid`。

### 样例

输入：
```text
17
Pop
PeekMedian
Push 3
PeekMedian
Push 2
PeekMedian
Push 1
PeekMedian
Pop
Pop
Push 5
Push 4
PeekMedian
Pop
Pop
Pop
Pop
```

输出：
```text
Invalid
Invalid
3
2
2
1
2
4
4
5
3
Invalid
```

## 题意

实现栈的 `Push key`、`Pop`、`PeekMedian`。中值定义：

* N 为偶数取第 `N/2` 小；
* N 为奇数取第 `(N+1)/2` 小。

即第 `(N+1)/2` 小（下取整）。非法操作（空栈 `Pop` 或 `PeekMedian`）输出 `Invalid`。

## 思路

* 用普通数组维护栈；
* 用树状数组（下标为 key，值域 ≤ 10^5）维护当前栈内元素的多重集；
* `PeekMedian` 在树状数组上二分出第 `(size+1)/2` 小。

## 实现要点

* 树状数组上倍增找第 k 小，O(log V)；
* `Push` 与 `Pop` 同时更新栈和树状数组。

### 优化（`sol_opt.cpp`）

分相计时方法：把 `sol.cpp` 拆成「解析全部指令」与「回放指令（含输出）」两段，每段只在
边界取一次时钟（进程内计时，`stdout` 走管道保持全缓冲）。最坏数据 big01 = 10^5 条指令
（5×10^4 次 `Push` + 5×10^4 次 `PeekMedian`），两版交替 best-of-9：

基线 **103.2 ms = 解析 91.3 + 主体 11.9**——九成时间耗在 `scanf` 上（10^5 行 × 1~2 次
`scanf`，本机每次约 0.9 µs），树状数组本身只占 2 ms 量级。

1. `scanf("%15s")` + `scanf("%d")` → `fread` 一次读入 + 手写解析（指令分派只看第 2 个
   字符 `p[1]`，不再把 `PeekMedian` 整串拷进 `char[16]`）：读入段 91.3 → 1.9 ms；
2. `printf("%d\n")` 每条一次 → 手写十进制（两位一组查表）写进 1 MB 缓冲、最后一次
   `fwrite`：对照版（同一份优化代码保留 `printf`）主体 14.3 ms，换成手写缓冲后 3.6 ms；
3. 倍增掩码 65536 直接写死，省掉每次 `PeekMedian` 现算 mask 的 17 次移位；
   栈从 `vector` 换成静态数组（`reserve` 之外不再有容量分支）。

最终 **5.5 ms**（18.7×）。端到端进程级 best-of-7：173 → 57 ms（3.0×），差额是本机约
40 ms 的固定进程启动开销（本题 10^5 条指令总耗时只有 5 ms 量级）。

## 验证

* 官方样例通过。
* `sol_opt.cpp` 官方样例 2 组与 `sol.cpp` 逐字节一致；
* 与 `sol.cpp` 随机对拍 300 组（n = 1、全非法操作、全相同 key、只有 Push + PeekMedian、
  10^5 规模混合，以及 `Push` 与 key 之间多打空白 / 行首多空格 / 插入空行等空白退化）零差异；
* n = 10^5 三组最坏数据（5×10^4 Push + 5×10^4 PeekMedian / 随机混合 / 5×10^4 Push + 5×10^4 Pop）
  两版输出一致，`sol_opt` 进程内 5.5 ms、进程级 43–60 ms；
* `g++ -O2 -std=c++17 -Wall -Wextra` 零警告。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解
sol.c      C11 实现（手写树状数组求第 k 小）
sol.py     Python 3 实现（树状数组 + 快速 IO）
sol_opt.cpp  优化版（进程内 18.7×，逻辑等价）
samples/   官方样例 1 组（official1）；自测样例 1 组（sample1）
```
