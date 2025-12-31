# 蓝桥杯省赛 / 国赛题解库（2020–2026）

从**第十一届（2020）**起的蓝桥杯软件赛全部组别真题，按「赛事 → 组别 → 场次」组织。
每道题一个目录，目录里是题解；当前状态见下表。

- 题目总数：**864**
- 已写题解：**182**（其余为占位目录，README 里标 `⏳ 待补题解`）
- 题单口径：**有官方卷的场次一律以蓝桥云课试卷为准**（题号、题目集合、顺序），
  官方卷未上线的场次（2020 第二/三场、2021 第二场、2024/2025 第二场、2026 国赛）保留洛谷题单
- 场次目录：**88** 个（省赛 + 国赛，含 A/B/C 组、Java、Python、研究生组）

## 目录结构

```
lanqiao/
├── README.md                 # 本文件
├── provincial/               # 省赛
│   ├── cpp-b/2023/           # 某组别某届（-2 表示第二场）
│   │   ├── README.md         # 本场题单
│   │   └── 03-冶炼金属/       # 每题目录：题号顺序 + 题名
│   │       ├── README.md     # 题面 / 思路 / 坑点 / 验证
│   │       └── sol.cpp       # 该组别语言的实现
└── national/                 # 国赛（结构同上）
```

命名约定：

- 组别目录：`cpp-a|b|c`、`java-a|b|c`、`python-a|b|c`、`grad`（研究生组）。
- 场次目录：`2020`、`2020-2`（第二场）、`2020-3`（第三场）。
- 题目目录：`NN-题名`，NN 为试卷内题号顺序（01 起）。
- 一题只存一份：试卷间共用的题目放在主组别目录，README 里注明其他组别也能用。

## 进度汇总

| 赛事 | 组别 | 题数 | 已写题解 |
| --- | --- | --- | --- |
| 省赛 | C/C++ A 组 | 82 | 71 |
| 省赛 | C/C++ B 组 | 112 | 111 |
| 省赛 | C/C++ C 组 | 34 | 0 |
| 省赛 | 研究生组 | 44 | 0 |
| 省赛 | Java A 组 | 34 | 0 |
| 省赛 | Java B 组 | 45 | 0 |
| 省赛 | Java C 组 | 16 | 0 |
| 省赛 | Python A 组 | 34 | 0 |
| 省赛 | Python B 组 | 45 | 0 |
| 省赛 | Python C 组 | 8 | 0 |
| 国赛 | C/C++ A 组 | 70 | 0 |
| 国赛 | C/C++ B 组 | 71 | 0 |
| 国赛 | C/C++ C 组 | 60 | 0 |
| 国赛 | 研究生组 | 58 | 0 |
| 国赛 | Java A 组 | 20 | 0 |
| 国赛 | Java B 组 | 31 | 0 |
| 国赛 | Java C 组 | 10 | 0 |
| 国赛 | Python A 组 | 40 | 0 |
| 国赛 | Python B 组 | 40 | 0 |
| 国赛 | Python C 组 | 10 | 0 |

## 场次清单

| 赛事 | 场次 | 组别 | 题数 | 已写 | 目录 |
| --- | --- | --- | --- | --- | --- |
| 省赛 | 第十一届（2020） 省赛 · C/C++ A 组 | C/C++ A 组 | 9 | 9 | [./provincial/cpp-a/2020/](./provincial/cpp-a/2020/) |
| 省赛 | 第十一届（2020） 省赛 第二场 · C/C++ A 组 | C/C++ A 组 | 8 | 8 | [./provincial/cpp-a/2020-2/](./provincial/cpp-a/2020-2/) |
| 省赛 | 第十二届（2021） 省赛 · C/C++ A 组 | C/C++ A 组 | 10 | 10 | [./provincial/cpp-a/2021/](./provincial/cpp-a/2021/) |
| 省赛 | 第十二届（2021） 省赛 第二场 · C/C++ A 组 | C/C++ A 组 | 6 | 6 | [./provincial/cpp-a/2021-2/](./provincial/cpp-a/2021-2/) |
| 省赛 | 第十三届（2022） 省赛 · C/C++ A 组 | C/C++ A 组 | 10 | 10 | [./provincial/cpp-a/2022/](./provincial/cpp-a/2022/) |
| 省赛 | 第十四届（2023） 省赛 · C/C++ A 组 | C/C++ A 组 | 10 | 10 | [./provincial/cpp-a/2023/](./provincial/cpp-a/2023/) |
| 省赛 | 第十五届（2024） 省赛 · C/C++ A 组 | C/C++ A 组 | 8 | 5 | [./provincial/cpp-a/2024/](./provincial/cpp-a/2024/) |
| 省赛 | 第十六届（2025） 省赛 · C/C++ A 组 | C/C++ A 组 | 8 | 8 | [./provincial/cpp-a/2025/](./provincial/cpp-a/2025/) |
| 省赛 | 第十六届（2025） 省赛 第二场 · C/C++ A 组 | C/C++ A 组 | 5 | 5 | [./provincial/cpp-a/2025-2/](./provincial/cpp-a/2025-2/) |
| 省赛 | 第十七届（2026） 省赛 · C/C++ A 组 | C/C++ A 组 | 8 | 0 | [./provincial/cpp-a/2026/](./provincial/cpp-a/2026/) |
| 省赛 | 第十一届（2020） 省赛 · C/C++ B 组 | C/C++ B 组 | 10 | 10 | [./provincial/cpp-b/2020/](./provincial/cpp-b/2020/) |
| 省赛 | 第十一届（2020） 省赛 第二场 · C/C++ B 组 | C/C++ B 组 | 11 | 11 | [./provincial/cpp-b/2020-2/](./provincial/cpp-b/2020-2/) |
| 省赛 | 第十一届（2020） 省赛 第三场 · C/C++ B 组 | C/C++ B 组 | 10 | 10 | [./provincial/cpp-b/2020-3/](./provincial/cpp-b/2020-3/) |
| 省赛 | 第十二届（2021） 省赛 · C/C++ B 组 | C/C++ B 组 | 10 | 9 | [./provincial/cpp-b/2021/](./provincial/cpp-b/2021/) |
| 省赛 | 第十二届（2021） 省赛 第二场 · C/C++ B 组 | C/C++ B 组 | 10 | 10 | [./provincial/cpp-b/2021-2/](./provincial/cpp-b/2021-2/) |
| 省赛 | 第十三届（2022） 省赛 · C/C++ B 组 | C/C++ B 组 | 10 | 10 | [./provincial/cpp-b/2022/](./provincial/cpp-b/2022/) |
| 省赛 | 第十四届（2023） 省赛 · C/C++ B 组 | C/C++ B 组 | 10 | 10 | [./provincial/cpp-b/2023/](./provincial/cpp-b/2023/) |
| 省赛 | 第十五届（2024） 省赛 · C/C++ B 组 | C/C++ B 组 | 7 | 7 | [./provincial/cpp-b/2024/](./provincial/cpp-b/2024/) |
| 省赛 | 第十五届（2024） 省赛 第二场 · C/C++ B 组 | C/C++ B 组 | 10 | 10 | [./provincial/cpp-b/2024-2/](./provincial/cpp-b/2024-2/) |
| 省赛 | 第十六届（2025） 省赛 · C/C++ B 组 | C/C++ B 组 | 8 | 8 | [./provincial/cpp-b/2025/](./provincial/cpp-b/2025/) |
| 省赛 | 第十六届（2025） 省赛 第二场 · C/C++ B 组 | C/C++ B 组 | 8 | 8 | [./provincial/cpp-b/2025-2/](./provincial/cpp-b/2025-2/) |
| 省赛 | 第十七届（2026） 省赛 · C/C++ B 组 | C/C++ B 组 | 8 | 8 | [./provincial/cpp-b/2026/](./provincial/cpp-b/2026/) |
| 省赛 | 第十四届（2023） 省赛 · C/C++ C 组 | C/C++ C 组 | 10 | 0 | [./provincial/cpp-c/2023/](./provincial/cpp-c/2023/) |
| 省赛 | 第十五届（2024） 省赛 · C/C++ C 组 | C/C++ C 组 | 8 | 0 | [./provincial/cpp-c/2024/](./provincial/cpp-c/2024/) |
| 省赛 | 第十六届（2025） 省赛 · C/C++ C 组 | C/C++ C 组 | 8 | 0 | [./provincial/cpp-c/2025/](./provincial/cpp-c/2025/) |
| 省赛 | 第十七届（2026） 省赛 · C/C++ C 组 | C/C++ C 组 | 8 | 0 | [./provincial/cpp-c/2026/](./provincial/cpp-c/2026/) |
| 省赛 | 第十五届（2024） 省赛 · 研究生组 | 研究生组 | 11 | 0 | [./provincial/grad/2024/](./provincial/grad/2024/) |
| 省赛 | 第十六届（2025） 省赛 · 研究生组 | 研究生组 | 11 | 0 | [./provincial/grad/2025/](./provincial/grad/2025/) |
| 省赛 | 第十七届（2026） 省赛 · 研究生组 | 研究生组 | 22 | 0 | [./provincial/grad/2026/](./provincial/grad/2026/) |
| 省赛 | 第十四届（2023） 省赛 · Java A 组 | Java A 组 | 10 | 0 | [./provincial/java-a/2023/](./provincial/java-a/2023/) |
| 省赛 | 第十五届（2024） 省赛 · Java A 组 | Java A 组 | 8 | 0 | [./provincial/java-a/2024/](./provincial/java-a/2024/) |
| 省赛 | 第十六届（2025） 省赛 · Java A 组 | Java A 组 | 8 | 0 | [./provincial/java-a/2025/](./provincial/java-a/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Java A 组 | Java A 组 | 8 | 0 | [./provincial/java-a/2026/](./provincial/java-a/2026/) |
| 省赛 | 第十三届（2022） 省赛 · Java B 组 | Java B 组 | 10 | 0 | [./provincial/java-b/2022/](./provincial/java-b/2022/) |
| 省赛 | 第十四届（2023） 省赛 · Java B 组 | Java B 组 | 11 | 0 | [./provincial/java-b/2023/](./provincial/java-b/2023/) |
| 省赛 | 第十五届（2024） 省赛 · Java B 组 | Java B 组 | 8 | 0 | [./provincial/java-b/2024/](./provincial/java-b/2024/) |
| 省赛 | 第十六届（2025） 省赛 · Java B 组 | Java B 组 | 8 | 0 | [./provincial/java-b/2025/](./provincial/java-b/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Java B 组 | Java B 组 | 8 | 0 | [./provincial/java-b/2026/](./provincial/java-b/2026/) |
| 省赛 | 第十六届（2025） 省赛 · Java C 组 | Java C 组 | 8 | 0 | [./provincial/java-c/2025/](./provincial/java-c/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Java C 组 | Java C 组 | 8 | 0 | [./provincial/java-c/2026/](./provincial/java-c/2026/) |
| 省赛 | 第十四届（2023） 省赛 · Python A 组 | Python A 组 | 10 | 0 | [./provincial/python-a/2023/](./provincial/python-a/2023/) |
| 省赛 | 第十五届（2024） 省赛 · Python A 组 | Python A 组 | 8 | 0 | [./provincial/python-a/2024/](./provincial/python-a/2024/) |
| 省赛 | 第十六届（2025） 省赛 · Python A 组 | Python A 组 | 8 | 0 | [./provincial/python-a/2025/](./provincial/python-a/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Python A 组 | Python A 组 | 8 | 0 | [./provincial/python-a/2026/](./provincial/python-a/2026/) |
| 省赛 | 第十三届（2022） 省赛 · Python B 组 | Python B 组 | 10 | 0 | [./provincial/python-b/2022/](./provincial/python-b/2022/) |
| 省赛 | 第十四届（2023） 省赛 · Python B 组 | Python B 组 | 11 | 0 | [./provincial/python-b/2023/](./provincial/python-b/2023/) |
| 省赛 | 第十五届（2024） 省赛 · Python B 组 | Python B 组 | 8 | 0 | [./provincial/python-b/2024/](./provincial/python-b/2024/) |
| 省赛 | 第十六届（2025） 省赛 · Python B 组 | Python B 组 | 8 | 0 | [./provincial/python-b/2025/](./provincial/python-b/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Python B 组 | Python B 组 | 8 | 0 | [./provincial/python-b/2026/](./provincial/python-b/2026/) |
| 省赛 | 第十七届（2026） 省赛 · Python C 组 | Python C 组 | 8 | 0 | [./provincial/python-c/2026/](./provincial/python-c/2026/) |
| 国赛 | 第十一届（2020） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | 0 | [./national/cpp-a/2020/](./national/cpp-a/2020/) |
| 国赛 | 第十二届（2021） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | 0 | [./national/cpp-a/2021/](./national/cpp-a/2021/) |
| 国赛 | 第十三届（2022） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | 0 | [./national/cpp-a/2022/](./national/cpp-a/2022/) |
| 国赛 | 第十四届（2023） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | 0 | [./national/cpp-a/2023/](./national/cpp-a/2023/) |
| 国赛 | 第十五届（2024） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | 0 | [./national/cpp-a/2024/](./national/cpp-a/2024/) |
| 国赛 | 第十六届（2025） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | 0 | [./national/cpp-a/2025/](./national/cpp-a/2025/) |
| 国赛 | 第十七届（2026） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | 0 | [./national/cpp-a/2026/](./national/cpp-a/2026/) |
| 国赛 | 第十一届（2020） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | 0 | [./national/cpp-b/2020/](./national/cpp-b/2020/) |
| 国赛 | 第十二届（2021） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | 0 | [./national/cpp-b/2021/](./national/cpp-b/2021/) |
| 国赛 | 第十三届（2022） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | 0 | [./national/cpp-b/2022/](./national/cpp-b/2022/) |
| 国赛 | 第十四届（2023） 国赛 · C/C++ B 组 | C/C++ B 组 | 11 | 0 | [./national/cpp-b/2023/](./national/cpp-b/2023/) |
| 国赛 | 第十五届（2024） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | 0 | [./national/cpp-b/2024/](./national/cpp-b/2024/) |
| 国赛 | 第十六届（2025） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | 0 | [./national/cpp-b/2025/](./national/cpp-b/2025/) |
| 国赛 | 第十七届（2026） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | 0 | [./national/cpp-b/2026/](./national/cpp-b/2026/) |
| 国赛 | 第十一届（2020） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | 0 | [./national/cpp-c/2020/](./national/cpp-c/2020/) |
| 国赛 | 第十二届（2021） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | 0 | [./national/cpp-c/2021/](./national/cpp-c/2021/) |
| 国赛 | 第十三届（2022） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | 0 | [./national/cpp-c/2022/](./national/cpp-c/2022/) |
| 国赛 | 第十四届（2023） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | 0 | [./national/cpp-c/2023/](./national/cpp-c/2023/) |
| 国赛 | 第十五届（2024） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | 0 | [./national/cpp-c/2024/](./national/cpp-c/2024/) |
| 国赛 | 第十六届（2025） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | 0 | [./national/cpp-c/2025/](./national/cpp-c/2025/) |
| 国赛 | 第十四届（2023） 国赛 · 研究生组 | 研究生组 | 16 | 0 | [./national/grad/2023/](./national/grad/2023/) |
| 国赛 | 第十五届（2024） 国赛 · 研究生组 | 研究生组 | 23 | 0 | [./national/grad/2024/](./national/grad/2024/) |
| 国赛 | 第十六届（2025） 国赛 · 研究生组 | 研究生组 | 19 | 0 | [./national/grad/2025/](./national/grad/2025/) |
| 国赛 | 第十四届（2023） 国赛 · Java A 组 | Java A 组 | 10 | 0 | [./national/java-a/2023/](./national/java-a/2023/) |
| 国赛 | 第十五届（2024） 国赛 · Java A 组 | Java A 组 | 10 | 0 | [./national/java-a/2024/](./national/java-a/2024/) |
| 国赛 | 第十四届（2023） 国赛 · Java B 组 | Java B 组 | 10 | 0 | [./national/java-b/2023/](./national/java-b/2023/) |
| 国赛 | 第十五届（2024） 国赛 · Java B 组 | Java B 组 | 11 | 0 | [./national/java-b/2024/](./national/java-b/2024/) |
| 国赛 | 第十六届（2025） 国赛 · Java B 组 | Java B 组 | 10 | 0 | [./national/java-b/2025/](./national/java-b/2025/) |
| 国赛 | 第十五届（2024） 国赛 · Java C 组 | Java C 组 | 10 | 0 | [./national/java-c/2024/](./national/java-c/2024/) |
| 国赛 | 第十四届（2023） 国赛 · Python A 组 | Python A 组 | 10 | 0 | [./national/python-a/2023/](./national/python-a/2023/) |
| 国赛 | 第十五届（2024） 国赛 · Python A 组 | Python A 组 | 10 | 0 | [./national/python-a/2024/](./national/python-a/2024/) |
| 国赛 | 第十六届（2025） 国赛 · Python A 组 | Python A 组 | 10 | 0 | [./national/python-a/2025/](./national/python-a/2025/) |
| 国赛 | 第十七届（2026） 国赛 · Python A 组 | Python A 组 | 10 | 0 | [./national/python-a/2026/](./national/python-a/2026/) |
| 国赛 | 第十四届（2023） 国赛 · Python B 组 | Python B 组 | 10 | 0 | [./national/python-b/2023/](./national/python-b/2023/) |
| 国赛 | 第十五届（2024） 国赛 · Python B 组 | Python B 组 | 10 | 0 | [./national/python-b/2024/](./national/python-b/2024/) |
| 国赛 | 第十六届（2025） 国赛 · Python B 组 | Python B 组 | 10 | 0 | [./national/python-b/2025/](./national/python-b/2025/) |
| 国赛 | 第十七届（2026） 国赛 · Python B 组 | Python B 组 | 10 | 0 | [./national/python-b/2026/](./national/python-b/2026/) |
| 国赛 | 第十六届（2025） 国赛 · Python C 组 | Python C 组 | 10 | 0 | [./national/python-c/2025/](./national/python-c/2025/) |

## 提交实测（最早一批 29 道）

最早完成的 29 道里，22 道在蓝桥云课找到了可提交的官方位，逐题提交 `sol.cpp`（C++ g++17）并交卷看明细：

| 场次 | 试卷 | 得分 | 通过 |
| --- | --- | --- | --- |
| `cpp-b/2020` | 第十一届省赛 C/C++ B 组 | 95 / 150 | 7 / 10 |
| `cpp-b/2021` | 第十二届省赛 C/C++ B 组 | 110 / 150 | 7 / 10 |
| （补测）`cpp-a/2020` 的两道 | 第十一届省赛 C/C++ A 组 | — | 2 / 2 |

结论分四类：

- **16 道测试点全过**：成绩分析、子串分值两道改投 A 组卷后 10/10 全过，其余 14 道在原卷全过；
- **2 道同名不同题**：「回文日期」（官方卷是区间计数版）、「卡片」（官方卷是「$k$ 种卡片」组合题），
  本地题面与官方卷题目不是同一道，交卷得 0 分只说明题目不同；
- **1 道超时**：`双向排序` 只写到 $O(mn\log n)$ 的模拟版，满分数据必然超时；
- **1 道未完成**：`括号序列` 仍是占位骨架。

2020 第二场（`cpp-b/2020-2`，即交换前的“第一场”那批题）在蓝桥云课没有对位试卷，未提交。

## 题解补齐（第一批）

本轮补齐省赛 C/C++ B 组全部 11 个场次，以及 A 组的 2020 / 2020-2 / 2021 / 2021-2 / 2022 / 2023 / 2025 / 2025-2，
共新增 **153** 道题解（总数 29 → 182）。

- 验证口径：每题 `sol.cpp` 编译后跑全部官方样例（`samples/official*.in|out`）逐字节比对；
  填空题没有样例，答案用两种以上独立做法互证（必要时 C++ + Python 双实现）。
- 编程题在官方样例之外还做了随机对拍（对暴力或另一种算法），对拍规模与结论写进各题「验证」一节。
- 已知限制（各题「坑点」有详细说明）：
  - `cpp-b/2020-3/05-上升子串`：官方数据 `inc.txt` 全网缺失，改为读标准输入，仅用题面 2×2 样例验证；
  - `cpp-b/2024-2/10-爬山`：现为「多起点贪心 + 局部搜索」，1500 组小数据对拍有 3 组差 1，非严格正确，待重写；
  - `cpp-a/2020/09-荒岛探测`：离散化近似求椭圆与三角形交面积，误差 <1e-3；
  - `cpp-a/2022/02-灭鼠先锋`：网传答案 `LLLV` 把胜负条件写反，本题是「填满者负」，答案 `VVVL`。
- 本轮只做本地验证，未再上蓝桥云课提交；省赛 A 组 2024/2026、C 组、研究生组与 Java/Python 组仍待补。

## 数据来源

- 题单与题号：**有官方卷的场次以蓝桥云课试卷为准**——题目集合、题号与顺序都按试卷重排；
  官方卷未上线的场次（2020 第二/三场、2021 第二场、2024/2025 第二场、2026 国赛）沿用洛谷题单。
- 题面：722 题照录蓝桥云课 `https://www.lanqiao.cn/paper/{试卷}/problem/{题}` 原文，来源行给出
  试卷名与题号，官方样例同时落到 `samples/official*.in|out`；112 题取自洛谷，30 道已写题解保留自撰题面。
- 样例：729 组官方样例；填空题无样例属正常。
- 题解与代码：本仓库自行撰写。

采集口径：

* 「题面」一节是官方原文照录，只做三件事：把小节标题降一级、合并被硬换行打断的中文词、抽走样例到 `samples/`。
  LaTeX 公式原样保留。
* 题目匹配按「同场次精确 → 只有连字符/空格差异才算同题」两档进行；不做跨场次模糊匹配，
  避免「车牌 / 卡牌」「求余 / 求和」这类错配。
* 官方卷没有收录、但洛谷有的题（如 2020 第二场的全部题目、部分同名不同题）不删除，
  留在原场次末尾或第二场，表格里照常列出。
* 蓝桥云课同一份试卷会混入其他组别的题（同场次 A/B 组共用），所以个别题的来源试卷与所在目录不同，
  以题面来源行为准。

**关于「题型」的已知限制**：C/C++ 卷的 5 道填空在洛谷是合并成一个条目，已按题面拆开；
Java/Python 卷的填空题在洛谷是独立条目、且不提供样例。题面补齐后，凡题面含「输入格式/输入描述」
即为编程题，可直接据此校正题型标注。


---

← 返回 [仓库总览](../README.md)
