# PAT (Top Level) Practice（`pat-top/`）

浙大 PTA 平台 PAT (Top Level) 练习题集，题集 ID `994805148990160896`，共 **35 题**，
每题 35 分、英文题面，题集已全收录。每题都有官方题面、官方样例（共 48 组）与
**C++17 / C11 / Python 3** 三版实现。

## 题目索引

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| 1001 Battle Over Cities - Hard Version | 最小生成树、Kruskal、枚举 | 枚举被攻占城市，Kruskal 求剩余图最小修复代价 | [`1001-battle-over-cities-hard`](1001-battle-over-cities-hard) |
| 1002 Business | 排序、背包 DP、状态剪枝 | 按截止期排序 + 时间轴 DP（已用天数 → 最大利润） | [`1002-business`](1002-business) |
| 1003 Universal Travel Sites | 网络流、Dinic、字符串编号 | 名字建图后跑 Dinic 最大流 | [`1003-universal-travel-sites`](1003-universal-travel-sites) |
| 1004 To Buy or Not to Buy - Hard Version | DFS + 剪枝、最受约束优先、下界估计 | DFS +「最受约束颜色优先」+ 多重下界剪枝 | [`1004-to-buy-or-not-to-buy-hard`](1004-to-buy-or-not-to-buy-hard) |
| 1005 Programming Pattern | 后缀数组、倍增、字典序最小 | 后缀数组按前 N 字符分组，取次数最多且字典序最小 | [`1005-programming-pattern`](1005-programming-pattern) |
| 1006 Tree Traversals - Hard Version | 递归回溯、前缀和判定、不唯一判定 | 回溯枚举根与切分，前缀和判左右值集合，检测多解 | [`1006-tree-traversals-hard`](1006-tree-traversals-hard) |
| 1007 Red-black Tree · 红黑树计数 | 树形 DP、黑高分层、卷积 | 按黑高分层，左右子树卷积 | [`1007-red-black-tree`](1007-red-black-tree) |
| 1008 Airline Routes · 航线往返查询 | 强连通分量、Tarjan、迭代写法 | A↔B 可行 ⇔ 同一 SCC，迭代 Tarjan | [`1008-airline-routes`](1008-airline-routes) |
| 1009 Triple Inversions · 三元逆序对 | 树状数组、前后缀统计 | 枚举中间元素，Σ 左大 × 右小 | [`1009-triple-inversions`](1009-triple-inversions) |
| 1010 Lehmer Code · Lehmer 码 | 树状数组、离散化 | 从右往左扫，查询名次前缀和 | [`1010-lehmer-code`](1010-lehmer-code) |
| 1011 Cut Rectangles · 切矩形 | 多边形凸性判定、旋转/翻转枚举、拼接合法性 | 枚举 8 种变换 × 贴合边，判定轴对齐矩形 | [`1011-cut-rectangles`](1011-cut-rectangles) |
| 1012 Greedy Snake | 状态记忆化搜索、位掩码、枚举加障碍 | (蛇头, 蛇身掩码) 记忆化搜索，再枚举加一个障碍 | [`1012-greedy-snake`](1012-greedy-snake) |
| 1013 Image Segmentation · 图像分割 | 最小生成树、Kruskal、并查集 | Kruskal + `w ≤ min(H(Cu), H(Cv))` 判据 | [`1013-image-segmentation`](1013-image-segmentation) |
| 1014 Circles of Friends | 并查集、多源 BFS、图的连通分量 | 并查集数朋友圈，分量内逐点 BFS 求直径 | [`1014-circles-of-friends`](1014-circles-of-friends) |
| 1015 Letter-moving Game | 子序列匹配、贪心、区间不变式 | 可不动的最长段 = T 的连续子串且为 S 的子序列 | [`1015-letter-moving-game`](1015-letter-moving-game) |
| 1016 Uniqueness of MST | Kruskal、并查集、等权边分组 | Kruskal + 同权边组内查环，判 MST 是否唯一 | [`1016-uniqueness-of-mst`](1016-uniqueness-of-mst) |
| 1017 The Best Peak Shape | LIS / LDS、二分、对称性打破平局 | 树状数组求 LIS / LDS，按长度与对称性取最优峰 | [`1017-the-best-peak-shape`](1017-the-best-peak-shape) |
| 1018 Subnumbers | 计数贡献法、模运算、前缀计数 | 按位贡献：数字 × 非零前缀数 × 10 的幂和 | [`1018-subnumbers`](1018-subnumbers) |
| 1019 Separate the Animals | 状态压缩、连通块枚举、洪水填充 | 枚举连通障碍集，洪水填充判洞数与动物连通性 | [`1019-separate-the-animals`](1019-separate-the-animals) |
| 1020 Delete At Most Two Characters | 不同子序列计数、按删除数分层 DP | 按「删除数」分层的不同子序列 DP | [`1020-delete-at-most-two-characters`](1020-delete-at-most-two-characters) |
| 1021 Safe Fruit | 最大独立集、分支限界、字典序/价格打破平局 | 最大独立集分支限界，数量优先、价格最小 | [`1021-safe-fruit`](1021-safe-fruit) |
| 1022 Werewolf | 子集和 DP、bitset、字典序贪心重构 | 说谎数化成狼人集合的线性函数 + 子集和 bitset DP | [`1022-werewolf`](1022-werewolf) |
| 1023 The Best Polygon | 区间 DP、凸多边形、叉积面积 | 枚举锚点 + 扇形三角剖分区间 DP 求最大面积 | [`1023-the-best-polygon`](1023-the-best-polygon) |
| 1024 Currency Exchange Centers | 最小生成树、Kruskal、等权分组的二次目标 | Kruskal + 同费用分组优先复用已收集的中心 | [`1024-currency-exchange-centers`](1024-currency-exchange-centers) |
| 1025 Keep at Most 100 Characters | 不同子序列计数、按长度 DP、去重 | 按长度的不同子序列 DP（长度上限 100） | [`1025-keep-at-most-100-characters`](1025-keep-at-most-100-characters) |
| 1026 String of Colorful Beads | 滑动窗口、双指针、价值求和 | 滑动窗口求最长「颜色互不相同」段 | [`1026-string-of-colorful-beads`](1026-string-of-colorful-beads) |
| 1027 Larry and Inversions | 逆序对、二维前缀和、增量计算 | 反转只翻段内逆序对，预处理后 O(1) 出答案 | [`1027-larry-and-inversions`](1027-larry-and-inversions) |
| 1028 Do All Roads Lead to Rome | 简单路径计数、可达性剪枝、路径点覆盖 | DFS 枚举 起点→ROM 简单路径并标记路径点，再检查起点可达点是否都被标记 | [`1028-do-all-roads-lead-to-rome`](1028-do-all-roads-lead-to-rome) |
| 1029 Array Cutting Score | 组合计数、Vandermonde 卷积、快速幂 | 段出现次数是组合数，乘幂求积（指数模 MOD−1） | [`1029-array-cutting-score`](1029-array-cutting-score) |
| 1030 Beautiful Subsequence | 补集计数、树状数组、按值域 DP | 补集：全子序列 − 相邻差都 > m 的子序列（树状数组） | [`1030-beautiful-subsequence`](1030-beautiful-subsequence) |
| 1031 Path to Infinity | 反向 DP、状态压缩、大计数、字典序贪心 | 从目标值倒推「哪些当前值能到目标」，再逐位贪心取 ASCII 最小可行字符 | [`1031-path-to-infinity`](1031-path-to-infinity) |
| 1032 Fighting the Monsters | 最小生成树、拟阵贪心、双目标 | 拟阵贪心：战力升序、武器降序的 MST | [`1032-fighting-the-monsters`](1032-fighting-the-monsters) |
| 1033 Strings of Red and Blue | 组合计数、子集和 DP、三角数判定 | 三角数判定 + 子集和 DP | [`1033-strings-of-red-and-blue`](1033-strings-of-red-and-blue) |
| 1034 Number Game | BFS、隐式图、值域截断 | 隐式图 BFS（±1、×N），值域截断 | [`1034-number-game`](1034-number-game) |
| 1035 Color the Tree | BST 还原、树形 DP、黑高集合 | 后序还原 BST + 黑高集合的树形 DP | [`1035-color-the-tree`](1035-color-the-tree) |

## 复验

本轮把 `pat-top/` 从 7 题补到 **35 题**（题集 35 题全收录），每题都放入官方题面、
官方样例（共 48 组）与 C++17 题解。统一复验方式：

```bash
g++ -O2 -std=c++17 -o /tmp/vv <题目>/sol.cpp
/tmp/vv < <题目>/samples/officialN.in | diff - <题目>/samples/officialN.out
```

结果：**35 题 48 组官方样例全部逐字通过**（比对时忽略行尾 `\r`）。
另外对 5 道容易写错的题做了额外交叉验证：

| 题目 | 交叉验证 |
| --- | --- |
| 1019 Separate the Animals | 与 Python 暴力枚举 C(15,8)=6435 个障碍集的结果一致 |
| 1022 Werewolf | 与暴力枚举 C(N,M) 在 300 组随机小数据上对拍一致 |
| 1020 Delete At Most Two Characters | 与暴力枚举「删 0/1/2 个」在 150 组随机串上对拍一致 |
| 1027 Larry and Inversions | 与「真的反转再数逆序对」在 n ≤ 8 的随机排列上对拍一致 |
| 1031 Path to Infinity | 输出表达式与官方样例逐字符一致（含 424007 这种大计数） |

## 三版实现补齐

`pat-top/` 35 题全部补上 **C11**（`sol.c`）与 **Python 3**（`sol.py`），
与 `pta/`、`misc/` 的体例对齐，全仓库 262 题统一为三版实现。

复验方式与上面一致（`gcc -O2 -std=c11`、`python sol.py` 逐题跑官方样例），
结果：**35 题 48 组官方样例 × 3 版实现全部逐字通过**。

翻译过程中额外做了大范围随机对拍（三版互拍 + 与暴力对照），覆盖到的题：
1002（300 组）、1003（200 组）、1004（150 组）、1005（60 组）、1006（100 组，
含多解情形）、1012（30 组小棋盘）、1014（150 组）、1015（150 组）、1016（200 组）、
1017（200 组）、1018（200 组）、1019（40 组）、1020（200 组）、1021（400 组）、
1022（150 组）、1023（40 组，按面积值比对）、1024（150 组）、1025（200 组）、
1026（200 组）、1027（200 组）、1028（150 组）、1029（200 组）、1030（200 组）、
1031（50 组）、1032（150 组）、1033（200 组）、1034（150 组）、1035（120 组）——
**全部 0 失败**。翻译过程中还顺带修掉两个潜伏问题：1002 的支配剪枝必须保留真实
天数键（稠密数组压缩会算错）、1021 的最优集快照要在「把候选加入集合之后」拍。

---

← 返回 [仓库总览](../README.md)
