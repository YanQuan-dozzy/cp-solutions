# L1-064 估值一亿的AI核心代码

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-064 |
| 考点 | 字符串 / 正则替换 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(N·len) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=1111914599412858885>（L1-064 估值一亿的AI核心代码）
> 时限 400 ms / 内存 65536 KB；本题 20 分，作者 陈越
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

![AI.jpg](~/3e7829fa-ed75-4890-acca-54a00fbac9d3.jpg)


以上图片来自新浪微博。

本题要求你实现一个稍微更值钱一点的 AI 英文问答程序，规则是：

- 无论用户说什么，首先把对方说的话在一行中原样打印出来；
- 消除原文中多余空格：把相邻单词间的多个空格换成 1 个空格，把行首尾的空格全部删掉，把标点符号前面的空格删掉；
- 把原文中所有大写英文字母变成小写，除了 `I`；
- 把原文中所有独立的 `can you`、`could you` 对应地换成 `I can`、`I could`—— 这里“独立”是指被空格或标点符号分隔开的单词；
- 把原文中所有独立的 `I` 和 `me` 换成 `you`；
- 把原文中所有的问号 `?` 换成惊叹号 `!`；
- 在一行中输出替换后的句子作为 AI 的回答。

### 输入格式

输入首先在第一行给出不超过 10 的正整数 N，随后 N 行，每行给出一句不超过 1000 个字符的、以回车结尾的用户的对话，对话为非空字符串，仅包括字母、数字、空格、可见的半角标点符号。

### 输出格式

按题面要求输出，每个 AI 的回答前要加上 `AI:` 和一个空格。

### 样例

输入：
```text
6
Hello ?
 Good to chat   with you
can   you speak Chinese?
Really?
Could you show me 5
What Is this prime? I,don 't know
```

输出：
```text
Hello ?
AI: hello!
 Good to chat   with you
AI: good to chat with you
can   you speak Chinese?
AI: I can speak chinese!
Really?
AI: really!
Could you show me 5
AI: I could show you 5
What Is this prime? I,don 't know
AI: what Is this prime! you,don't know
```

## 题意

实现一个「AI 问答」：原样回显输入，然后规整空格、去标点前空格、问号变感叹号、除 `I` 外全部小写，并把独立的 `can you`/`could you` 换成 `I can`/`I could`、独立的 `I`/`me` 换成 `you`。

## 思路

逐行处理：先 trim 并把连续空格压成一个，再删掉标点前的空格，把 `?` 换成 `!`，除字符 `I` 外的小写化，最后做四组「整词」替换。替换要用占位符过渡，否则先换出的 `I can` 会被后面的 `I→you` 再改一遍。

## 实现要点
- 替换顺序有坑：先把 `can you` 换成占位符，再做 `I`/`me`→`you`，最后把占位符还原成 `I can`；
- 小写化只跳过字符 `I`，所以 `Is` 会变成 `Is`（首字母保留大写）；
- 「独立」按词边界算，`I,don't` 里的 `I` 也要替换；标点前的空格要先删掉。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 1 组全部通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 1 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（由本人在 PTA 的 Python AC 提交改写为 C++）
sol.c      C11 实现（手写整词边界替换，替代 std::regex）
sol.py     Python 3 实现（bytes + re 子模块，逐行处理）
samples/   官方样例 1 组（official1）
```
