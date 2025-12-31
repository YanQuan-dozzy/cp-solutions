# cp-solutions

个人算法题解集。每道题一个目录，包含**题意整理、思路推导、复杂度、实现细节与踩坑、
验证方式、可编译的代码和样例**，方便日后复习，也希望对路过的同学有用。

代码以 C++17 为主（L3-024 另附 Rust 等价实现，2020 L3-3 另附 C/Rust 对照实现）。
C++ 代码在本机 GCC 16.2（MinGW-w64）下以 `-O2` 编译、通过样例与随机对拍验证；
C/Rust 对照实现的编译方式见对应题目录的 README。

## 题目索引

### PTA 团体程序设计天梯赛

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| L3-021 神坛 | 计算几何 | 枚举极点 + 极角排序；另有严格正确的旋转扫描版 | [`pta/L3-021-min-area-triangle`](pta/L3-021-min-area-triangle) |
| L3-022 地铁一日游 | 最短路 / 闭包 | Floyd + 每个点的可下车集合 + bitset 传递闭包 | [`pta/L3-022-metro-tour`](pta/L3-022-metro-tour) |
| L3-024 Oriol和David | 启发式搜索 / 双人路径规划 | 随机重启 + 2-opt\\* 后缀交换 + ILS，最小化双人 makespan | [`pta/L3-024-oriol-david`](pta/L3-024-oriol-david) |
| L3-033 教科书般的亵渎 | 概率 / 状压 DP | 转化为"剩余血量恰为 1..M" + 掩码 DP + 贪心剪枝 | [`pta/L3-033-xiedu`](pta/L3-033-xiedu) |
| L3-034 超能力者大赛 | 模拟 / 最短路 | 按题意逐日模拟，(时间, 边数) 字典序 Floyd | [`pta/L3-034-superpower`](pta/L3-034-superpower) |
| L3-036 血染钟楼 | 计数 / 线段树 | 并集签名唯一 ⇔ 二维偏序，吉司机线段树 + BIT | [`pta/L3-036-blood-clocktower`](pta/L3-036-blood-clocktower) |
| L3-039 攀岩 | 计算几何 / 瓶颈路 | 三点最小覆盖圆 + min-max Dijkstra + MST 下界剪枝 | [`pta/L3-039-climbing`](pta/L3-039-climbing) |
| L3-040 人生就像一场旅行 | 最短路 | Floyd 维护 (最小旅费, 最大心情) 双关键字 | [`pta/L3-040-travel`](pta/L3-040-travel) |
| 2020 L3-3 可怜的复杂度 | 期望 / 容斥 | 子串容斥 + 划分 DP；优化版复用状态自动机 + 前缀和 | [`pta/2020-L3-3-poor-complexity`](pta/2020-L3-3-poor-complexity) |
| 夺宝大赛 | BFS | 大本营反向 BFS + 按时间分桶，同刻 ≥2 支全灭 | [`pta/duobao-dasai`](pta/duobao-dasai) |
| L1-116 普及赛排名 | 简单计数 | 统计评级分 < 1700 的人数 | [`pta/L1-116-pujisai-rank`](pta/L1-116-pujisai-rank) |
| L1-120 智慧文本编辑器 | 字符串模拟 | 查找前 3 次 / 整串插入 / 区间翻转 | [`pta/L1-120-smart-editor`](pta/L1-120-smart-editor) |
| L2-008 最长对称子串 | 字符串 / 中心扩展 | 枚举奇偶中心向两侧扩展 | [`pta/L2-008-longest-symmetric`](pta/L2-008-longest-symmetric) |
| L2-009 抢红包 | 模拟 / 排序 | 净收入排序；整数拆出元与分避免浮点误差 | [`pta/L2-009-red-envelope`](pta/L2-009-red-envelope) |
| L2-011 玩转二叉树 | 二叉树 / 层序 | 中序 + 前序重建，先右后左层序即镜面反转 | [`pta/L2-011-mirror-tree`](pta/L2-011-mirror-tree) |
| L2-013 红色警报 | 连通性 | 每删一点重算连通块，数量增加才报警 | [`pta/L2-013-red-alert`](pta/L2-013-red-alert) |
| L2-018 多项式A除以B | 多项式长除 | map 存项，显式删最高次防浮点残差 | [`pta/L2-018-poly-division`](pta/L2-018-poly-division) |
| L2-023 图着色问题 | 图 / 哈希 | 不同颜色数恰为 K 且每条边两端异色 | [`pta/L2-023-graph-coloring`](pta/L2-023-graph-coloring) |
| L2-025 分而治之 | 图 / 标记 | 剩余城市之间不存在任何边 | [`pta/L2-025-divide-conquer`](pta/L2-025-divide-conquer) |
| L2-027 名人堂与代金券 | 排序 / 并列名次 | 成绩降序账号升序；名次 = 1 + 严格更高人数 | [`pta/L2-027-hall-of-fame`](pta/L2-027-hall-of-fame) |
| L2-030 冰岛人 | 哈希 / 祖先判定 | 后缀判性别与父名，倍增判五代内共同祖先 | [`pta/L2-030-icelandic-names`](pta/L2-030-icelandic-names) |
| L2-032 彩虹瓶 | 栈 / 模拟 | 栈顶连续匹配装填，注意容量上限 | [`pta/L2-032-rainbow-bottle`](pta/L2-032-rainbow-bottle) |
| L2-036 网红点打卡攻略 | 模拟 | 邻接矩阵检查"走遍每点一次"的打卡序列 | [`pta/L2-036-influencer-checkin`](pta/L2-036-influencer-checkin) |
| L2-038 病毒溯源 | 树 / DFS | 逆后序求高度，最大高度孩子中取编号最小 | [`pta/L2-038-virus-chain`](pta/L2-038-virus-chain) |
| L2-043 龙龙送外卖 | 树 / LCA | 并集子树边数 E、最深 D，答案 2E − D | [`pta/L2-043-dragon-delivery`](pta/L2-043-dragon-delivery) |
| L2-044 大众情人 | Floyd | 取"异性到本人最大距离"最小的人 | [`pta/L2-044-popular-lover`](pta/L2-044-popular-lover) |
| L3-002 特殊堆栈 | 栈 / 树状数组 | BIT 上二分第 (size+1)/2 小 | [`pta/L3-002-special-stack`](pta/L3-002-special-stack) |
| L3-003 社交集群 | 并查集 | 同一兴趣的首现者与人合并 | [`pta/L3-003-social-cluster`](pta/L3-003-social-cluster) |
| L3-004 肿瘤诊断 | 三维 BFS | 六连通洪水填充，体积 ≥ T 累加 | [`pta/L3-004-tumor`](pta/L3-004-tumor) |
| L3-005 垃圾箱分布 | Dijkstra | 每个候选跑最短路，按最小距离/平均距离选优 | [`pta/L3-005-trash-bin`](pta/L3-005-trash-bin) |
| L3-007 天梯地图 | 双关键字最短路 | (时间,长度)/(长度,边数) 字典序 Dijkstra | [`pta/L3-007-ladder-map`](pta/L3-007-ladder-map) |
| L3-008 喊山 | BFS | 最远距离的节点中取编号最小 | [`pta/L3-008-mountain-shout`](pta/L3-008-mountain-shout) |
| L3-009 长城 | 计算几何 / 上凸壳 | 上凸壳顶点数 − 1，叉积用 __int128 | [`pta/L3-009-great-wall`](pta/L3-009-great-wall) |
| L3-015 球队食物链 | 状压 DP | 固定起点 1，g[mask][last] 可达性 + 逐位贪心 | [`pta/L3-015-team-food-chain`](pta/L3-015-team-food-chain) |
| L3-017 森森快递 | 贪心 / 线段树 | 右端点排序，区间取 min 后区间减 | [`pta/L3-017-sensen-express`](pta/L3-017-sensen-express) |
| L3-020 至多删三个字符 | DP / 去重 | f[i][j] 删 j 个的本质不同串，按上次出现去重 | [`pta/L3-020-delete-three`](pta/L3-020-delete-three) |

### PAT / 其他

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| 红黑树计数 | 树形 DP | 按黑高分层，左右子树卷积 | [`pat/red-black-tree-count`](pat/red-black-tree-count) |
| 航线往返查询 | 强连通分量 | A↔B 可行 ⇔ 同一 SCC，迭代 Tarjan | [`misc/airline-roundtrip`](misc/airline-roundtrip) |
| 图像分割 | MST / 并查集 | Kruskal + `w ≤ min(H(Cu), H(Cv))` 判据 | [`misc/image-segmentation`](misc/image-segmentation) |
| 三元逆序对 | 树状数组 | 枚举中间元素，Σ 左大 × 右小 | [`misc/triple-inversions`](misc/triple-inversions) |
| 切矩形 | 计算几何 | 枚举 8 种变换 × 贴合边，判定轴对齐矩形 | [`misc/cut-rectangle`](misc/cut-rectangle) |
| 完美树 | 树形 DP | 子树黑点数只能是 ⌊s/2⌋/⌈s/2⌉，取 delta 最小的孩子 | [`misc/perfect-tree`](misc/perfect-tree) |
| DFS 序逆序对之和 | 组合计数 | 答案 = P·(A + B/2)，A 用 Euler 序 + BIT | [`misc/dfs-order-inversions`](misc/dfs-order-inversions) |
| 传送门 | 动态序列 | 半边节点拆环 + 带翻转 Treap 维护相邻乘积 | [`misc/portal`](misc/portal) |
| Lehmer 码 | 树状数组 | 从右往左扫，查询名次前缀和 | [`misc/lehmer-code`](misc/lehmer-code) |
| 国际关系模型（切比雪夫距离和） | 闭式求和 | 正方形层计数 + min 多项式求和，O(nm) | [`misc/influence-chebyshev-distance`](misc/influence-chebyshev-distance) |
| 寻宝图（岛屿统计） | 网格 BFS | 连通块计数并标记是否含宝藏格 | [`misc/treasure-map`](misc/treasure-map) |
| 蛇语 | 字符串 / 哈希 | 按每字拼音首字母签名分组，组内字典序 | [`misc/snake-language`](misc/snake-language) |
| 鱼与熊掌 | 倒排索引 | 物品→拥有者列表，时间戳标记求交集 | [`misc/fish-and-paw`](misc/fish-and-paw) |
| 点赞狂魔 | 哈希 / 排序 | 不同标签数降序，出现均值升序 | [`misc/like-maniac`](misc/like-maniac) |
| 括号拆解 | 表达式解析 | 递归下降 + 后序输出每步操作 | [`misc/bracket-breakdown`](misc/bracket-breakdown) |

## 目录结构

```
pta/<题号>-<slug>/
  README.md        题意、思路、复杂度、坑点、验证
  sol.cpp          题解（若有多个版本会加后缀，如 sol_opt / sol_sweep）
  sol_opt.c        可选的 C 对照实现
  sol_opt.rs       可选的 Rust 对照实现
  brute.cpp        暴力 / 对拍程序（部分题目）
  gen.cpp          数据生成器（部分题目）
  samples/         sample*.in / sample*.out
```

## 编译与运行

```bash
g++ -O2 -std=c++17 -o sol sol.cpp
./sol < samples/sample1.in

# 可选的 C / Rust 对照实现
gcc -O2 -std=c11 -o sol_opt_c sol_opt.c
rustc -O sol_opt.rs -o sol_opt_rs
```

个别题目（如 L3-033）需要 C++17 的结构化绑定；L3-021 的两个版本分别对应
"PTA 数据可 AC"和"严格正确"，README 里有说明。

## 说明

* 题目版权归 PTA / 出题人所有。本仓库中的"题意"是按题面与实现整理的**重述**，
  便于离线阅读，不是官方原文；样例若为自测数据会在该题 README 中注明。
* 已验证的结论（对拍组数、实测耗时）写在各题 README 的"验证"一节；
  未做验证的地方会明确写"仅自测"，不夸大。
* 仓库只收题目相关的内容：源码、样例、暴力与生成器。可执行文件、编译中间产物和
  大体量随机测试数据不入库。

## License

[MIT](LICENSE)
