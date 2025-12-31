# L2-030 冰岛人

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L2-030 |
| 考点 | 哈希、父子关系、倍增/祖先判定 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O((N + M) log N) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=1111914599412858887>（L2-030 冰岛人）
> 时限 400 ms / 内存 65536 KB；本题 25 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

2018年世界杯，冰岛队因1:1平了强大的阿根廷队而一战成名。好事者发现冰岛人的名字后面似乎都有个“松”（son），于是有网友科普如下：

![iceland.JPG](https://images.ptausercontent.com/73226e55-2588-4d45-b049-a6e72de90872.JPG)

冰岛人沿用的是维京人古老的父系姓制，孩子的姓等于父亲的名加后缀，如果是儿子就加 sson，女儿则加 sdottir。因为冰岛人口较少，为避免近亲繁衍，本地人交往前先用个 App 查一下两人祖宗若干代有无联系。本题就请你实现这个 App 的功能。

### 输入格式

输入首先在第一行给出一个正整数 N（1 < N ≤ 10⁵），为当地人口数。随后 N 行，每行给出一个人名，格式为：`名 姓（带性别后缀）`，两个字符串均由不超过 20 个小写的英文字母组成。维京人后裔是可以通过姓的后缀判断其性别的，其他人则是在姓的后面加 `m` 表示男性、`f` 表示女性。题目保证给出的每个维京家族的起源人都是男性。

随后一行给出正整数 M，为查询数量。随后 M 行，每行给出一对人名，格式为：`名1 姓1 名2 姓2`。注意：这里的`姓`是不带后缀的。四个字符串均由不超过 20 个小写的英文字母组成。

题目保证不存在两个人是同名的。

### 输出格式

对每一个查询，根据结果在一行内显示以下信息：

- 若两人为异性，且五代以内无公共祖先，则输出 `Yes`；
- 若两人为异性，但五代以内（不包括第五代）有公共祖先，则输出 `No`；
- 若两人为同性，则输出 `Whatever`；
- 若有一人不在名单内，则输出 `NA`。

所谓“五代以内无公共祖先”是指两人的公共祖先（如果存在的话）必须比任何一方的曾祖父辈分高。

### 样例

输入：
```text
15
chris smithm
adam smithm
bob adamsson
jack chrissson
bill chrissson
mike jacksson
steve billsson
tim mikesson
april mikesdottir
eric stevesson
tracy timsdottir
james ericsson
patrick jacksson
robin patricksson
will robinsson
6
tracy tim james eric
will robin tracy tim
april mike steve bill
bob adam eric steve
tracy tim tracy tim
x man april mikes
```

输出：
```text
Yes
No
No
Whatever
Whatever
NA
```

## 题意

冰岛人用父系姓：儿子在父亲名后加 `sson`，女儿加 `sdottir`；非维京人则在姓后加
`m`/`f` 表示性别。给定 N 个人的全名，回答 M 次询问，每次给出两个人的"名 + 不带后缀的姓"：

* 有人不在名单 → `NA`；
* 同性 → `Whatever`；
* 异性且共同祖先比任何一方的曾祖父辈分更高（即距两人都 ≥4 代）→ `Yes`；
* 否则（五代以内、不含第五代，存在共同祖先）→ `No`。

## 思路

* 由姓的后缀判断性别，并还原父亲的名（去掉 `sson` / `sdottir`），用"名"映射到人；
* 用 `depth` + 倍增表支持 `isAncestor(a,b)` 判定；
* 对查询双方，各自取距离 0..3 的祖先（即本人到曾祖父），检查是否为对方的祖先，
  是则说明存在"五代以内"的公共祖先 → `No`。

## 实现要点

* 查询中的姓不带后缀，因此用**名**在人名表中定位；
* 距离 4 的代（高祖辈）允许，故只检查距离 0..3。

## 验证

* 官方样例 6 条查询全部通过：`Yes / No / No / Whatever / Whatever / NA`。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在全部样例 2 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解
sol.c      C11 实现（手写字符串哈希 + 倍增）
sol.py     Python 3 实现（dict 建树 + array 倍增表）
samples/   官方样例 1 组（official1）；自测样例 1 组（sample1）
```
