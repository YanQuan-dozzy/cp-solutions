# L1-059 敲笨钟

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-059 |
| 考点 | 字符串 / 切分 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(N·len) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=1111914599412858880>（L1-059 敲笨钟）
> 时限 400 ms / 内存 65536 KB；本题 20 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

微博上有个自称“大笨钟V”的家伙，每天敲钟催促码农们爱惜身体早点睡觉。为了增加敲钟的趣味性，还会糟改几句古诗词。其糟改的方法为：去网上搜寻压“ong”韵的古诗词，把句尾的三个字换成“敲笨钟”。例如唐代诗人李贺有名句曰：“寻章摘句老雕虫，晓月当帘挂玉弓”，其中“虫”（chong）和“弓”（gong）都压了“ong”韵。于是这句诗就被糟改为“寻章摘句老雕虫，晓月当帘敲笨钟”。

现在给你一大堆古诗词句，要求你写个程序自动将压“ong”韵的句子糟改成“敲笨钟”。

### 输入格式

输入首先在第一行给出一个不超过 20 的正整数 N。随后 N 行，每行用汉语拼音给出一句古诗词，分上下两半句，用逗号 `,` 分隔，句号 `.` 结尾。相邻两字的拼音之间用一个空格分隔。题目保证每个字的拼音不超过 6 个字符，每行字符的总长度不超过 100，并且下半句诗至少有 3 个字。

### 输出格式

对每一行诗句，判断其是否压“ong”韵。即上下两句末尾的字都是“ong”结尾。如果是压此韵的，就按题面方法糟改之后输出，输出格式同输入；否则输出 `Skipped`，即跳过此句。

### 样例

输入：
```text
5
xun zhang zhai ju lao diao chong, xiao yue dang lian gua yu gong.
tian sheng wo cai bi you yong, qian jin san jin huan fu lai.
xue zhui rou zhi leng wei rong, an xiao chen jing shu wei long.
zuo ye xing chen zuo ye feng, hua lou xi pan gui tang dong.
ren xian gui hua luo, ye jing chun shan kong.
```

输出：
```text
xun zhang zhai ju lao diao chong, xiao yue dang lian qiao ben zhong.
Skipped
xue zhui rou zhi leng wei rong, an xiao chen jing qiao ben zhong.
Skipped
Skipped
```

## 题意

判断每句诗是否上下两句的末字都读作 ong 韵；是则把下半句最后三个字换成「qiao ben zhong」，否则输出 `Skipped`。

## 思路

按逗号切出上下半句并去掉句末的 `.`，再各取最后一个拼音判断是否以 `ong` 结尾。压韵时把下半句按空格切开，保留前若干个字，末尾拼上 `qiao ben zhong.`。

## 实现要点
- 上下两句都要以 ong 结尾才算压韵，缺一不可；
- 下半句至少有 3 个字，所以替换时不会越界；
- 改写后句末的句点、逗号位置要与原句一致（保留 `,` 和 `.`）。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 1 组全部通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（fgets 整行读入，isspace 手写切词）
sol.py     Python 3 实现（split 切词，endswith 判 ong 韵脚）
samples/   官方样例 1 组（official1）
```
