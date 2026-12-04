# 蓝桥杯省赛 / 国赛题解库（2020–2026）

从**第十一届（2020）**起的蓝桥杯软件赛全部组别真题，按「赛事 → 组别 → 场次」组织。
每道题一个目录，目录里是题解；当前状态见下表。

- 题目总数：**1009**，全部有实现，没有占位目录（其中 **126** 题按官方题库口径补录，目录以题号命名；其余 **883** 个按试卷题序编号）
- 实现语言：按组别给主语言——C++ **676**、Java **158**、Python **179**；596、1024 等 4 个目录同时给了两种语言，故语言合计 1013 略大于题数
- 已知问题：**4** 题在题目 README 标 ⚠️——2 题存疑（拼数字：最大范围满分解法未定位；运动会：洛谷标「疑似错题」），
  2 题只拿部分分（羊圈、背包问题），逐题说明见「验证」「坑点」两节
- OJ 实测：**749** 题（**960** 个目录）逐题提交蓝桥云课判题，**748** 题 100% 通过，仅 `20135 排练` 因平台判题端异常（`code 10102`）无法评测（同题另一题号 `20285` 已 100%）；
  判题数据随题存于 `samples/judge*.in|out`，逐题结果见 [OJ-VERIFIED.md](OJ-VERIFIED.md)（只记得分，不记提交 id）
- 语言级验真：同一道题在不同语言场次各存一份**本语言实现**，语言间独立提交，不因 C++ 通过就当作 Java/Python 也通过。
  两轮累计复测 146 个「题号 + 语言」组合（跨语言题 114 道）：Java 69 项中 68 项 100%、Python3 77 项中 74 项 100%，
  仅剩 3 项未满分（21625 Python 大用例超时；20135 平台判题端异常、3495 题号错挂，均非代码问题），
  逐项记在对应场次目录的「多语言实测」一节，索引见
  [各语言实现验真](OJ-VERIFIED.md#各语言实现验真2026-12-04)
- 题单口径：**有官方卷的场次一律以蓝桥云课试卷为准**（题号、题目集合、顺序），
  官方卷未上线的场次（2020 第二/三场、2021 第二场、2024/2025 第二场、2026 国赛）保留洛谷题单
- 场次目录：**91** 个（省赛 + 国赛，含 A/B/C 组、Java、Python、研究生组）

文档约定：**不写提交 id**——平台提交记录 id 属于账号数据，题解 README 与索引只记得分、通过率和卡点，
规则见 [OJ-VERIFIED.md](OJ-VERIFIED.md#记录规则)。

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

| 赛事 | 组别 | 题数 | C++ | Java | Python |
| --- | --- | --- | --- | --- | --- |
| 省赛 | C/C++ A 组 | 82 | 82 | 1 | 1 |
| 省赛 | C/C++ B 组 | 112 | 112 | 0 | 0 |
| 省赛 | C/C++ C 组 | 67 | 67 | 0 | 0 |
| 省赛 | Java A 组 | 34 | 0 | 34 | 0 |
| 省赛 | Java B 组 | 45 | 0 | 45 | 0 |
| 省赛 | Java C 组 | 16 | 0 | 16 | 0 |
| 省赛 | Python A 组 | 34 | 0 | 0 | 34 |
| 省赛 | Python B 组 | 45 | 0 | 0 | 45 |
| 省赛 | Python C 组 | 8 | 0 | 0 | 8 |
| 省赛 | 研究生组 | 45 | 45 | 0 | 0 |
| 国赛 | C/C++ A 组 | 70 | 70 | 0 | 0 |
| 国赛 | C/C++ B 组 | 71 | 71 | 1 | 1 |
| 国赛 | C/C++ C 组 | 60 | 60 | 0 | 0 |
| 国赛 | Java A 组 | 20 | 0 | 20 | 0 |
| 国赛 | Java B 组 | 31 | 0 | 31 | 0 |
| 国赛 | Java C 组 | 10 | 0 | 10 | 0 |
| 国赛 | Python A 组 | 40 | 0 | 0 | 40 |
| 国赛 | Python B 组 | 40 | 0 | 0 | 40 |
| 国赛 | Python C 组 | 10 | 0 | 0 | 10 |
| 国赛 | 研究生组 | 81 | 81 | 0 | 0 |
| 省模拟赛 | 补题（2020–2023） | 88 | 88 | 0 | 0 |
| **合计** | — | **1009** | 676 | 158 | 179 |

## 场次清单

| 赛事 | 场次 | 组别 | 题数 | 实现语言 | 目录 |
| --- | --- | --- | --- | --- | --- |
| 省赛 | 第十一届（2020） 省赛 · C/C++ A 组 | C/C++ A 组 | 9 | C++ | [./provincial/cpp-a/2020/](./provincial/cpp-a/2020/) |
| 省赛 | 第十一届（2020） 省赛 第二场 · C/C++ A 组 | C/C++ A 组 | 8 | C++ / Java / Python | [./provincial/cpp-a/2020-2/](./provincial/cpp-a/2020-2/) |
| 省赛 | 第十二届（2021） 省赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./provincial/cpp-a/2021/](./provincial/cpp-a/2021/) |
| 省赛 | 第十二届（2021） 省赛 第二场 · C/C++ A 组 | C/C++ A 组 | 6 | C++ | [./provincial/cpp-a/2021-2/](./provincial/cpp-a/2021-2/) |
| 省赛 | 第十三届（2022） 省赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./provincial/cpp-a/2022/](./provincial/cpp-a/2022/) |
| 省赛 | 第十四届（2023） 省赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./provincial/cpp-a/2023/](./provincial/cpp-a/2023/) |
| 省赛 | 第十五届（2024） 省赛 · C/C++ A 组 | C/C++ A 组 | 8 | C++ | [./provincial/cpp-a/2024/](./provincial/cpp-a/2024/) |
| 省赛 | 第十六届（2025） 省赛 · C/C++ A 组 | C/C++ A 组 | 8 | C++ | [./provincial/cpp-a/2025/](./provincial/cpp-a/2025/) |
| 省赛 | 第十六届（2025） 省赛 第二场 · C/C++ A 组 | C/C++ A 组 | 5 | C++ | [./provincial/cpp-a/2025-2/](./provincial/cpp-a/2025-2/) |
| 省赛 | 第十七届（2026） 省赛 · C/C++ A 组 | C/C++ A 组 | 8 | C++ | [./provincial/cpp-a/2026/](./provincial/cpp-a/2026/) |
| 省赛 | 第十一届（2020） 省赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./provincial/cpp-b/2020/](./provincial/cpp-b/2020/) |
| 省赛 | 第十一届（2020） 省赛 第二场 · C/C++ B 组 | C/C++ B 组 | 11 | C++ | [./provincial/cpp-b/2020-2/](./provincial/cpp-b/2020-2/) |
| 省赛 | 第十一届（2020） 省赛 第三场 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./provincial/cpp-b/2020-3/](./provincial/cpp-b/2020-3/) |
| 省赛 | 第十二届（2021） 省赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./provincial/cpp-b/2021/](./provincial/cpp-b/2021/) |
| 省赛 | 第十二届（2021） 省赛 第二场 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./provincial/cpp-b/2021-2/](./provincial/cpp-b/2021-2/) |
| 省赛 | 第十三届（2022） 省赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./provincial/cpp-b/2022/](./provincial/cpp-b/2022/) |
| 省赛 | 第十四届（2023） 省赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./provincial/cpp-b/2023/](./provincial/cpp-b/2023/) |
| 省赛 | 第十五届（2024） 省赛 · C/C++ B 组 | C/C++ B 组 | 7 | C++ | [./provincial/cpp-b/2024/](./provincial/cpp-b/2024/) |
| 省赛 | 第十五届（2024） 省赛 第二场 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./provincial/cpp-b/2024-2/](./provincial/cpp-b/2024-2/) |
| 省赛 | 第十六届（2025） 省赛 · C/C++ B 组 | C/C++ B 组 | 8 | C++ | [./provincial/cpp-b/2025/](./provincial/cpp-b/2025/) |
| 省赛 | 第十六届（2025） 省赛 第二场 · C/C++ B 组 | C/C++ B 组 | 8 | C++ | [./provincial/cpp-b/2025-2/](./provincial/cpp-b/2025-2/) |
| 省赛 | 第十七届（2026） 省赛 · C/C++ B 组 | C/C++ B 组 | 8 | C++ | [./provincial/cpp-b/2026/](./provincial/cpp-b/2026/) |
| 省赛 | 第十一届（2020） 省赛 · C/C++ C 组 | C/C++ C 组 | 10 | C++ | [./provincial/cpp-c/2020/](./provincial/cpp-c/2020/) |
| 省赛 | 第十二届（2021） 省赛 · C/C++ C 组 | C/C++ C 组 | 6 | C++ | [./provincial/cpp-c/2021/](./provincial/cpp-c/2021/) |
| 省赛 | 第十四届（2023） 省赛 · C/C++ C 组 | C/C++ C 组 | 10 | C++ | [./provincial/cpp-c/2023/](./provincial/cpp-c/2023/) |
| 省赛 | 第十五届（2024） 省赛 · C/C++ C 组 | C/C++ C 组 | 8 | C++ | [./provincial/cpp-c/2024/](./provincial/cpp-c/2024/) |
| 省赛 | 第十六届（2025） 省赛 · C/C++ C 组 | C/C++ C 组 | 8 | C++ | [./provincial/cpp-c/2025/](./provincial/cpp-c/2025/) |
| 省赛 | 第十七届（2026） 省赛 · C/C++ C 组 | C/C++ C 组 | 8 | C++ | [./provincial/cpp-c/2026/](./provincial/cpp-c/2026/) |
| 省赛 | 第十五届（2024） 省赛 · 研究生组 | 研究生组 | 11 | C++ | [./provincial/grad/2024/](./provincial/grad/2024/) |
| 省赛 | 第十六届（2025） 省赛 · 研究生组 | 研究生组 | 11 | C++ | [./provincial/grad/2025/](./provincial/grad/2025/) |
| 省赛 | 第十七届（2026） 省赛 · 研究生组 | 研究生组 | 22 | C++ | [./provincial/grad/2026/](./provincial/grad/2026/) |
| 省赛 | 第十四届（2023） 省赛 · Java A 组 | Java A 组 | 10 | Java | [./provincial/java-a/2023/](./provincial/java-a/2023/) |
| 省赛 | 第十五届（2024） 省赛 · Java A 组 | Java A 组 | 8 | Java | [./provincial/java-a/2024/](./provincial/java-a/2024/) |
| 省赛 | 第十六届（2025） 省赛 · Java A 组 | Java A 组 | 8 | Java | [./provincial/java-a/2025/](./provincial/java-a/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Java A 组 | Java A 组 | 8 | Java | [./provincial/java-a/2026/](./provincial/java-a/2026/) |
| 省赛 | 第十三届（2022） 省赛 · Java B 组 | Java B 组 | 10 | Java | [./provincial/java-b/2022/](./provincial/java-b/2022/) |
| 省赛 | 第十四届（2023） 省赛 · Java B 组 | Java B 组 | 11 | Java | [./provincial/java-b/2023/](./provincial/java-b/2023/) |
| 省赛 | 第十五届（2024） 省赛 · Java B 组 | Java B 组 | 8 | Java | [./provincial/java-b/2024/](./provincial/java-b/2024/) |
| 省赛 | 第十六届（2025） 省赛 · Java B 组 | Java B 组 | 8 | Java | [./provincial/java-b/2025/](./provincial/java-b/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Java B 组 | Java B 组 | 8 | Java | [./provincial/java-b/2026/](./provincial/java-b/2026/) |
| 省赛 | 第十六届（2025） 省赛 · Java C 组 | Java C 组 | 8 | Java | [./provincial/java-c/2025/](./provincial/java-c/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Java C 组 | Java C 组 | 8 | Java | [./provincial/java-c/2026/](./provincial/java-c/2026/) |
| 省赛 | 第十四届（2023） 省赛 · Python A 组 | Python A 组 | 10 | Python | [./provincial/python-a/2023/](./provincial/python-a/2023/) |
| 省赛 | 第十五届（2024） 省赛 · Python A 组 | Python A 组 | 8 | Python | [./provincial/python-a/2024/](./provincial/python-a/2024/) |
| 省赛 | 第十六届（2025） 省赛 · Python A 组 | Python A 组 | 8 | Python | [./provincial/python-a/2025/](./provincial/python-a/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Python A 组 | Python A 组 | 8 | Python | [./provincial/python-a/2026/](./provincial/python-a/2026/) |
| 省赛 | 第十三届（2022） 省赛 · Python B 组 | Python B 组 | 10 | Python | [./provincial/python-b/2022/](./provincial/python-b/2022/) |
| 省赛 | 第十四届（2023） 省赛 · Python B 组 | Python B 组 | 11 | Python | [./provincial/python-b/2023/](./provincial/python-b/2023/) |
| 省赛 | 第十五届（2024） 省赛 · Python B 组 | Python B 组 | 8 | Python | [./provincial/python-b/2024/](./provincial/python-b/2024/) |
| 省赛 | 第十六届（2025） 省赛 · Python B 组 | Python B 组 | 8 | Python | [./provincial/python-b/2025/](./provincial/python-b/2025/) |
| 省赛 | 第十七届（2026） 省赛 · Python B 组 | Python B 组 | 8 | Python | [./provincial/python-b/2026/](./provincial/python-b/2026/) |
| 省赛 | 第十七届（2026） 省赛 · Python C 组 | Python C 组 | 8 | Python | [./provincial/python-c/2026/](./provincial/python-c/2026/) |
| 国赛 | 第十一届（2020） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./national/cpp-a/2020/](./national/cpp-a/2020/) |
| 国赛 | 第十二届（2021） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./national/cpp-a/2021/](./national/cpp-a/2021/) |
| 国赛 | 第十三届（2022） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./national/cpp-a/2022/](./national/cpp-a/2022/) |
| 国赛 | 第十四届（2023） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./national/cpp-a/2023/](./national/cpp-a/2023/) |
| 国赛 | 第十五届（2024） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./national/cpp-a/2024/](./national/cpp-a/2024/) |
| 国赛 | 第十六届（2025） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./national/cpp-a/2025/](./national/cpp-a/2025/) |
| 国赛 | 第十七届（2026） 国赛 · C/C++ A 组 | C/C++ A 组 | 10 | C++ | [./national/cpp-a/2026/](./national/cpp-a/2026/) |
| 国赛 | 第十一届（2020） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ / Java / Python | [./national/cpp-b/2020/](./national/cpp-b/2020/) |
| 国赛 | 第十二届（2021） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./national/cpp-b/2021/](./national/cpp-b/2021/) |
| 国赛 | 第十三届（2022） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./national/cpp-b/2022/](./national/cpp-b/2022/) |
| 国赛 | 第十四届（2023） 国赛 · C/C++ B 组 | C/C++ B 组 | 11 | C++ | [./national/cpp-b/2023/](./national/cpp-b/2023/) |
| 国赛 | 第十五届（2024） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./national/cpp-b/2024/](./national/cpp-b/2024/) |
| 国赛 | 第十六届（2025） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./national/cpp-b/2025/](./national/cpp-b/2025/) |
| 国赛 | 第十七届（2026） 国赛 · C/C++ B 组 | C/C++ B 组 | 10 | C++ | [./national/cpp-b/2026/](./national/cpp-b/2026/) |
| 国赛 | 第十一届（2020） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | C++ | [./national/cpp-c/2020/](./national/cpp-c/2020/) |
| 国赛 | 第十二届（2021） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | C++ | [./national/cpp-c/2021/](./national/cpp-c/2021/) |
| 国赛 | 第十三届（2022） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | C++ | [./national/cpp-c/2022/](./national/cpp-c/2022/) |
| 国赛 | 第十四届（2023） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | C++ | [./national/cpp-c/2023/](./national/cpp-c/2023/) |
| 国赛 | 第十五届（2024） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | C++ | [./national/cpp-c/2024/](./national/cpp-c/2024/) |
| 国赛 | 第十六届（2025） 国赛 · C/C++ C 组 | C/C++ C 组 | 10 | C++ | [./national/cpp-c/2025/](./national/cpp-c/2025/) |
| 国赛 | 第十一届（2020） 国赛 · 研究生组 | 研究生组 | 4 | C++ | [./national/grad/2020/](./national/grad/2020/) |
| 国赛 | 第十四届（2023） 国赛 · 研究生组 | 研究生组 | 16 | C++ | [./national/grad/2023/](./national/grad/2023/) |
| 国赛 | 第十五届（2024） 国赛 · 研究生组 | 研究生组 | 23 | C++ | [./national/grad/2024/](./national/grad/2024/) |
| 国赛 | 第十六届（2025） 国赛 · 研究生组 | 研究生组 | 19 | C++ | [./national/grad/2025/](./national/grad/2025/) |
| 国赛 | 第十四届（2023） 国赛 · Java A 组 | Java A 组 | 10 | Java | [./national/java-a/2023/](./national/java-a/2023/) |
| 国赛 | 第十五届（2024） 国赛 · Java A 组 | Java A 组 | 10 | Java | [./national/java-a/2024/](./national/java-a/2024/) |
| 国赛 | 第十四届（2023） 国赛 · Java B 组 | Java B 组 | 10 | Java | [./national/java-b/2023/](./national/java-b/2023/) |
| 国赛 | 第十五届（2024） 国赛 · Java B 组 | Java B 组 | 11 | Java | [./national/java-b/2024/](./national/java-b/2024/) |
| 国赛 | 第十六届（2025） 国赛 · Java B 组 | Java B 组 | 10 | Java | [./national/java-b/2025/](./national/java-b/2025/) |
| 国赛 | 第十五届（2024） 国赛 · Java C 组 | Java C 组 | 10 | Java | [./national/java-c/2024/](./national/java-c/2024/) |
| 国赛 | 第十四届（2023） 国赛 · Python A 组 | Python A 组 | 10 | Python | [./national/python-a/2023/](./national/python-a/2023/) |
| 国赛 | 第十五届（2024） 国赛 · Python A 组 | Python A 组 | 10 | Python | [./national/python-a/2024/](./national/python-a/2024/) |
| 国赛 | 第十六届（2025） 国赛 · Python A 组 | Python A 组 | 10 | Python | [./national/python-a/2025/](./national/python-a/2025/) |
| 国赛 | 第十七届（2026） 国赛 · Python A 组 | Python A 组 | 10 | Python | [./national/python-a/2026/](./national/python-a/2026/) |
| 国赛 | 第十四届（2023） 国赛 · Python B 组 | Python B 组 | 10 | Python | [./national/python-b/2023/](./national/python-b/2023/) |
| 国赛 | 第十五届（2024） 国赛 · Python B 组 | Python B 组 | 10 | Python | [./national/python-b/2024/](./national/python-b/2024/) |
| 国赛 | 第十六届（2025） 国赛 · Python B 组 | Python B 组 | 10 | Python | [./national/python-b/2025/](./national/python-b/2025/) |
| 国赛 | 第十七届（2026） 国赛 · Python B 组 | Python B 组 | 10 | Python | [./national/python-b/2026/](./national/python-b/2026/) |
| 国赛 | 第十六届（2025） 国赛 · Python C 组 | Python C 组 | 10 | Python | [./national/python-c/2025/](./national/python-c/2025/) |

## 数据来源

- 题单与题号：**有官方卷的场次以蓝桥云课试卷为准**——题目集合、题号与顺序都按试卷重排；
  官方卷未上线的场次（2020 第二/三场、2021 第二场、2024/2025 第二场、2026 国赛）沿用洛谷题单。
- 题面：**722** 题照录蓝桥云课 `https://www.lanqiao.cn/paper/{试卷}/problem/{题}` 原文，来源行给出
  试卷名与题号，官方样例同时落到 `samples/official*.in|out`；**145** 题取自蓝桥云课题库 `problems/{题号}`
  （2026-12 按题库口径补录的题），**142** 题取自洛谷（官方卷未上线，或洛谷条目更完整），来源行给洛谷题号。
- 样例：**728** 组官方样例，覆盖 **622** 题；没有样例的 **387** 题绝大多数是填空题（本就没有样例），
  其余是原卷与题库条目都不给样例的编程题。
- 判题数据：**178** 组，落在 **161** 个目录，取自蓝桥云课提交详情页的「下载输入/输出数据」，按 `samples/judge*.in|out` 单独命名，
  与官方样例不混用——判题数据不是题面样例。
- 题解与代码：本仓库自行撰写；一道题可以有多个语言文件（`sol.cpp` / `sol.java` / `sol.py`），按组别给主语言。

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

> 新增场次按同样结构追加，进度表与统计数字同步更新即可。

---

← 返回 [仓库总览](../README.md)

