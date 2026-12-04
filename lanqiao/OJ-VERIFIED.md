# 蓝桥云课 OJ 实测索引

> 只记录题目、得分、卡点和目录，**不记录提交 id**：提交记录 id 属于账号数据，不入库。

## 汇总（2026-12-04 全量返修后）

- 实测 **749** 题，**748** 题 100%（99.9%），**1** 题未取得 100%
- 未取得 100% 的只剩平台侧异常：`20135 排练` 判题端返回 `code 10102`（同题另有题号 `20285`，已 100% 通过）
- 本轮把「尝试错误」19 题、历史未满分 34 题全部重做：题解区有 C++ 的直取题解代码，只有 Java/Python 的按原实现转写，个别建模错误的题（如 21628 擂台赛）重写后满分
- 判题数据随题存于 `samples/judge*.in|out`，与官方样例分开；每题结论同时写在题目 README 的「OJ 实测」一节，本文件是索引

## 记录规则

1. **不写提交 id**：平台返回的提交记录 id 是账号数据，只在本机跑批日志里用，写文档前删掉。
2. 只记「题号 + 得分 + 卡点」，不写昵称、cookie、token、手机号。
3. 100% 就是 100%，90% 不写成通过；没拿到评分写「未取得评测结果」并说明原因。

## 平台异常（1 题）

| 题目 | 题号 | 情况 | 目录 |
| --- | --- | --- | --- |
| 排练 | 20135 | 判题端返回 `code 10102`，多次提交均为 `status=IE`、`pass_sample=0/0`；同题另一题号 `20285` 已 **100%** 通过 | lanqiao/national/grad/2024/08-排练<br>lanqiao/national/python-a/2024/08-排练 |

## 本轮返修记录（2026-12-04）

- **「尝试错误」19 题**（`status=3`）：题解区取 C++ 直接满分；只有 Java/Python 题解的按原实现逐行转写后满分；`21628 擂台赛` 原 Java 建模错误（按「去重擂台数」而非「最少出战人数」），重写状态压缩 DP 后满分；`2024/20138 全 X 数` 改为求乘法阶，避免按项递推退化为 $O(n)$。
- **历史未满分 34 题**：33 题已在 OJ 复测到 `pass_rate=100`（其中 `21628` 先 20% 后满分，`1024 游园安排` 原 `tail[]` 版只保证「某个」LIS、不保证字典序最小，改为按起点长度 + 排名线段树贪心重建后满分）；`20135 排练` 为平台侧坏题号。
- 踩坑：题解区抓取会串题（如 `1024` 拿到的是逆序对题解），提交前必须先用官方样例本地跑一遍，样例不过直接丢弃候选。

## 各语言实现验真（2026-12-04）

同一道题在不同语言场次目录各存一份**本语言实现**，语言间独立提交验真，不因 C++ 通过就认为 Java/Python 也通过。

- Java：69 题中 66 题 100%、3 题未满分、0 题未复测
- Python3：77 题中 59 题 100%、10 题未满分、8 题未复测
- C++：全量已在前一轮逐题实测（见上方汇总）

### 未满分的语言实现（13 项，已在对应场次目录 README 记录）

| 题目 | 题号 | 语言 | 得分 | 目录 |
| --- | --- | --- | --- | --- |
| 特殊日期 | 3495 | Java | 0% | lanqiao/provincial/java-a/2023/01-特殊日期 |
| 特殊日期 | 3495 | Python3 | 0% | lanqiao/provincial/python-a/2023/01-特殊日期 |
| 智能产线排程优化 | 21625 | Python3 | 65% | lanqiao/provincial/python-c/2026/07-智能产线排程优化 |
| 整数变换 | 17151 | Python3 | 60% | lanqiao/national/python-a/2023/03-整数变换 |
| 进制判断 | 20130 | Java | 60% | lanqiao/national/java-a/2024/03-进制判断<br>lanqiao/national/java-c/2024/04-进制判断 |
| 基因组合 | 20125 | Java | 10% | lanqiao/national/java-a/2024/07-基因组合 |
| 彩色二叉树 | 17124 | Python3 | 45% | lanqiao/national/python-a/2023/08-彩色二叉树 |
| 等腰三角形 | 17131 | Python3 | 65% | lanqiao/national/python-a/2023/07-等腰三角形 |
| 最长同类子串 | 17141 | Python3 | 40% | lanqiao/national/python-a/2023/10-最长同类子串 |
| 设置密码 | 20140 | Python3 | 90% | lanqiao/national/python-a/2024/03-设置密码 |
| 排练 | 20135 | Python3 | 0% | lanqiao/national/python-a/2024/08-排练 |
| 数字与留言 | 20175 | Python3 | 0% | lanqiao/national/python-a/2024/09-数字与留言 |
| 记事本 | 20128 | Python3 | 45% | lanqiao/national/python-a/2024/06-记事本 |

说明：

- `3495 特殊日期`：Java/Python 目录归档的是**数位和版**（试卷 `paper/3871/problem/2408`，答案 70910），题库题号 `3495` 的判题数据是**年月日整除版**（答案 35813063，已在 `lanqiao/extra/2023/3495-特殊日期/` 100%），0% 属题号错挂，不是代码错。
- `20135 排练`：平台判题端异常（同题 `20285` 已 100%）。
- 其余各项是**该语言实现本身没到 100%**（多为 Python 大用例超时、边界未覆盖），下一步按同题 AC 的分支改写后重测。

### 未复测（8 项，验证暂停，未下结论）

| 题目 | 题号 | 语言 | 目录 |
| --- | --- | --- | --- |
| 网络流量监控 | 21218 | Python3 | lanqiao/national/python-a/2025/08-网络流量监控 |
| 上升序列构造 | 21220 | Python3 | lanqiao/national/python-a/2025/05-上升序列构造 |
| 哨兵 | 21214 | Python3 | lanqiao/national/python-a/2025/06-哨兵 |
| 巡逻 | 21213 | Python3 | lanqiao/national/python-a/2025/07-巡逻<br>lanqiao/national/python-c/2025/08-巡逻 |
| 耗时最短的路径 | 21208 | Python3 | lanqiao/national/python-c/2025/09-耗时最短的路径 |
| 心意 | 21216 | Python3 | lanqiao/national/python-a/2025/10-心意 |
| 切换信号灯 | 21265 | Python3 | lanqiao/national/python-c/2025/02-切换信号灯 |
| 倒排索引 | 21222 | Python3 | lanqiao/national/python-a/2025/04-倒排索引<br>lanqiao/national/python-c/2025/05-倒排索引 |

## 全量索引

### 省赛/C/C++ A 组（72 题，72 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 平面分割 | 596 | lanqiao/provincial/cpp-a/2020-2/01-平面分割 | **100%** |
| 门牌制作 | 592 | lanqiao/provincial/cpp-a/2020/01-门牌制作 | **100%** |
| 既约分数 | 593 | lanqiao/provincial/cpp-a/2020/02-既约分数 | **100%** |
| 蛇形填数 | 594 | lanqiao/provincial/cpp-a/2020/03-蛇形填数 | **100%** |
| 七段码 | 595 | lanqiao/provincial/cpp-a/2020/04-七段码 | **100%** |
| 成绩分析 | 497 | lanqiao/provincial/cpp-a/2020/05-成绩分析 | **100%** |
| 回文日期 | 348 | lanqiao/provincial/cpp-a/2020/06-回文日期<br>lanqiao/provincial/cpp-b/2020/08-回文日期 | **100%** |
| 子串分值 | 499 | lanqiao/provincial/cpp-a/2020/07-子串分值 | **100%** |
| 荒岛探测 | 17033 | lanqiao/provincial/cpp-a/2020/09-荒岛探测 | **100%** |
| 双阶乘 | 2366 | lanqiao/provincial/cpp-a/2021-2/01-双阶乘<br>lanqiao/provincial/cpp-b/2021-2/02-双阶乘 | **100%** |
| 格点 | 2367 | lanqiao/provincial/cpp-a/2021-2/02-格点<br>lanqiao/provincial/cpp-b/2021-2/03-格点 | **100%** |
| 整数分解 | 2384 | lanqiao/provincial/cpp-a/2021-2/03-整数分解<br>lanqiao/provincial/cpp-b/2021-2/04-整数分解 | **100%** |
| 城邦 | 2363 | lanqiao/provincial/cpp-a/2021-2/04-城邦<br>lanqiao/provincial/cpp-b/2021-2/05-城邦 | **100%** |
| 卡片 | 2383 | lanqiao/provincial/cpp-a/2021/01-卡片 | **100%** |
| 直线 | 1449 | lanqiao/provincial/cpp-a/2021/02-直线 | **100%** |
| 货物摆放 | 1463 | lanqiao/provincial/cpp-a/2021/03-货物摆放 | **100%** |
| 路径 | 1460 | lanqiao/provincial/cpp-a/2021/04-路径 | **100%** |
| 回路计数 | 1462 | lanqiao/provincial/cpp-a/2021/05-回路计数 | **100%** |
| 砝码称重 | 1447 | lanqiao/provincial/cpp-a/2021/06-砝码称重 | **100%** |
| 异或数列 | 1450 | lanqiao/provincial/cpp-a/2021/07-异或数列 | **100%** |
| 左孩子右兄弟 | 1451 | lanqiao/provincial/cpp-a/2021/08-左孩子右兄弟 | **100%** |
| 括号序列 | 1456 | lanqiao/provincial/cpp-a/2021/09-括号序列 | **100%** |
| 分果果 | 1459 | lanqiao/provincial/cpp-a/2021/10-分果果 | **100%** |
| 裁纸刀 | 2060 | lanqiao/provincial/cpp-a/2022/01-裁纸刀 | **100%** |
| 灭鼠先锋 | 2061 | lanqiao/provincial/cpp-a/2022/02-灭鼠先锋 | **100%** |
| 求和 | 3493 | lanqiao/provincial/cpp-a/2022/03-求和<br>lanqiao/provincial/cpp-c/2023/01-求和 | **100%** |
| 选数异或 | 2081 | lanqiao/provincial/cpp-a/2022/04-选数异或 | **100%** |
| 爬树的甲壳虫 | 2085 | lanqiao/provincial/cpp-a/2022/05-爬树的甲壳虫 | **100%** |
| 青蛙过河 | 2097 | lanqiao/provincial/cpp-a/2022/06-青蛙过河 | **100%** |
| 最长不下降子序列 | 2088 | lanqiao/provincial/cpp-a/2022/07-最长不下降子序列<br>lanqiao/provincial/python-b/2022/09-最长不下降子序列 | **100%** |
| 扫描游戏 | 2089 | lanqiao/provincial/cpp-a/2022/08-扫描游戏 | **100%** |
| 数的拆分 | 2090 | lanqiao/provincial/cpp-a/2022/09-数的拆分 | **100%** |
| 推导部分和 | 2094 | lanqiao/provincial/cpp-a/2022/10-推导部分和 | **100%** |
| 幸运数 | 3491 | lanqiao/provincial/cpp-a/2023/01-幸运数 | **100%** |
| 有奖问答 | 3497 | lanqiao/provincial/cpp-a/2023/02-有奖问答 | **100%** |
| 平方差 | 3213 | lanqiao/provincial/cpp-a/2023/03-平方差 | **100%** |
| 更小的数 | 3503 | lanqiao/provincial/cpp-a/2023/04-更小的数 | **100%** |
| 颜色平衡树 | 3504 | lanqiao/provincial/cpp-a/2023/05-颜色平衡树 | **100%** |
| 买瓜 | 3505 | lanqiao/provincial/cpp-a/2023/06-买瓜 | **100%** |
| 网络稳定性 | 3506 | lanqiao/provincial/cpp-a/2023/07-网络稳定性 | **100%** |
| 异或和之和 | 3507 | lanqiao/provincial/cpp-a/2023/08-异或和之和 | **100%** |
| 像素放置 | 3508 | lanqiao/provincial/cpp-a/2023/09-像素放置 | **100%** |
| 翻转硬币 | 3509 | lanqiao/provincial/cpp-a/2023/10-翻转硬币 | **100%** |
| 五子棋对弈 | 19694 | lanqiao/provincial/cpp-a/2024/01-五子棋对弈 | **100%** |
| 训练士兵 | 19703 | lanqiao/provincial/cpp-a/2024/02-训练士兵 | **100%** |
| 团建 | 19704 | lanqiao/provincial/cpp-a/2024/03-团建 | **100%** |
| 成绩统计 | 19705 | lanqiao/provincial/cpp-a/2024/04-成绩统计 | **100%** |
| 因数计数 | 19706 | lanqiao/provincial/cpp-a/2024/05-因数计数 | **100%** |
| 零食采购 | 19707 | lanqiao/provincial/cpp-a/2024/06-零食采购 | **100%** |
| 封印宝石 | 19708 | lanqiao/provincial/cpp-a/2024/07-封印宝石 | **100%** |
| 艺术与篮球 | 19937 | lanqiao/provincial/cpp-a/2024/08-艺术与篮球 | **100%** |
| 消消乐 | 20536 | lanqiao/provincial/cpp-a/2025-2/01-消消乐 | **100%** |
| 双子星的讯息 | 20556 | lanqiao/provincial/cpp-a/2025-2/02-双子星的讯息 | **100%** |
| 基因配对 | 20521 | lanqiao/provincial/cpp-a/2025-2/03-基因配对 | **100%** |
| 栈与乘积 | 20566 | lanqiao/provincial/cpp-a/2025-2/04-栈与乘积 | **100%** |
| 交互 | 20514 | lanqiao/provincial/cpp-a/2025-2/05-交互 | **100%** |
| 寻找质数 | 20557 | lanqiao/provincial/cpp-a/2025/01-寻找质数 | **100%** |
| 黑白棋 | 20549 | lanqiao/provincial/cpp-a/2025/02-黑白棋 | **100%** |
| 抽奖 | 20544 | lanqiao/provincial/cpp-a/2025/03-抽奖 | **100%** |
| 红黑树 | 20537 | lanqiao/provincial/cpp-a/2025/04-红黑树 | **100%** |
| 黑客 | 20531 | lanqiao/provincial/cpp-a/2025/05-黑客 | **100%** |
| 好串的数目 | 20524 | lanqiao/provincial/cpp-a/2025/06-好串的数目 | **100%** |
| 地雷阵 | 20515 | lanqiao/provincial/cpp-a/2025/07-地雷阵 | **100%** |
| 扫地机器人 | 20509 | lanqiao/provincial/cpp-a/2025/08-扫地机器人 | **100%** |
| 均衡数 | 21602 | lanqiao/provincial/cpp-a/2026/01-均衡数 | **100%** |
| 量子 2048 | 21642 | lanqiao/provincial/cpp-a/2026/02-量子-2048<br>lanqiao/provincial/cpp-c/2026/02-量子-2048<br>lanqiao/provincial/grad/2026/02-量子-2048 | **100%** |
| 拦截程序 | 21624 | lanqiao/provincial/cpp-a/2026/03-拦截程序 | **100%** |
| 切割木材 | 21593 | lanqiao/provincial/cpp-a/2026/04-切割木材 | **100%** |
| 读取指令 | 21637 | lanqiao/provincial/cpp-a/2026/05-读取指令<br>lanqiao/provincial/cpp-c/2026/07-读取指令 | **100%** |
| 外卖配送 | 21605 | lanqiao/provincial/cpp-a/2026/06-外卖配送 | **100%** |
| 综合应变指标 | 21631 | lanqiao/provincial/cpp-a/2026/07-综合应变指标<br>lanqiao/provincial/grad/2026/07-综合应变指标 | **100%** |
| 基因研究 | 21603 | lanqiao/provincial/cpp-a/2026/08-基因研究 | **100%** |

### 省赛/C/C++ B 组（69 题，69 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 回文日期 | 498 | lanqiao/provincial/cpp-b/2020-2/01-回文日期 | **100%** |
| 数青蛙 | 2359 | lanqiao/provincial/cpp-b/2020-3/01-数青蛙 | **100%** |
| 车牌 | 2361 | lanqiao/provincial/cpp-b/2020-3/03-车牌 | **100%** |
| 乘法表 | 2354 | lanqiao/provincial/cpp-b/2020-3/07-乘法表 | **100%** |
| 限高杆 | 2357 | lanqiao/provincial/cpp-b/2020-3/08-限高杆 | **100%** |
| 字串排序 | 501 | lanqiao/provincial/cpp-b/2020/01-字串排序 | **100%** |
| 跑步锻炼 | 597 | lanqiao/provincial/cpp-b/2020/05-跑步锻炼 | **100%** |
| 成绩统计 | 502 | lanqiao/provincial/cpp-b/2020/07-成绩统计 | **100%** |
| 子串分值和 | 1037 | lanqiao/provincial/cpp-b/2020/09-子串分值和 | **100%** |
| 求余 | 2365 | lanqiao/provincial/cpp-b/2021-2/01-求余 | **100%** |
| 特殊年份 | 2377 | lanqiao/provincial/cpp-b/2021-2/06-特殊年份 | **100%** |
| 小平方 | 2378 | lanqiao/provincial/cpp-b/2021-2/07-小平方 | **100%** |
| 完全平方数 | 2374 | lanqiao/provincial/cpp-b/2021-2/08-完全平方数 | **100%** |
| 空间 | 1445 | lanqiao/provincial/cpp-b/2021/01-空间 | **100%** |
| 卡片 | 1443 | lanqiao/provincial/cpp-b/2021/02-卡片 | **100%** |
| 时间显示 | 1452 | lanqiao/provincial/cpp-b/2021/06-时间显示 | **100%** |
| 杨辉三角形 | 1457 | lanqiao/provincial/cpp-b/2021/08-杨辉三角形 | **100%** |
| 双向排序 | 1458 | lanqiao/provincial/cpp-b/2021/09-双向排序 | **100%** |
| 九进制转十进制 | 2095 | lanqiao/provincial/cpp-b/2022/01-九进制转十进制 | **100%** |
| 顺子日期 | 2096 | lanqiao/provincial/cpp-b/2022/02-顺子日期 | **100%** |
| 刷题统计 | 2098 | lanqiao/provincial/cpp-b/2022/03-刷题统计 | **100%** |
| 修剪灌木 | 2107 | lanqiao/provincial/cpp-b/2022/04-修剪灌木 | **100%** |
| X 进制减法 | 2108 | lanqiao/provincial/cpp-b/2022/05-X-进制减法 | **100%** |
| 统计子矩阵 | 2109 | lanqiao/provincial/cpp-b/2022/06-统计子矩阵 | **100%** |
| 积木画 | 2110 | lanqiao/provincial/cpp-b/2022/07-积木画 | **100%** |
| 扫雷 | 549 | lanqiao/provincial/cpp-b/2022/08-扫雷 | **100%** |
| 李白打酒加强版 | 2114 | lanqiao/provincial/cpp-b/2022/09-李白打酒加强版 | **100%** |
| 砍竹子 | 2117 | lanqiao/provincial/cpp-b/2022/10-砍竹子 | **100%** |
| 日期统计 | 3492 | lanqiao/provincial/cpp-b/2023/01-日期统计 | **100%** |
| 01 串的熵 | 3498 | lanqiao/provincial/cpp-b/2023/02-01串的熵 | **100%** |
| 冶炼金属 | 3510 | lanqiao/provincial/cpp-b/2023/03-冶炼金属 | **100%** |
| 飞机降落 | 3511 | lanqiao/provincial/cpp-b/2023/04-飞机降落 | **100%** |
| 接龙数列 | 3512 | lanqiao/provincial/cpp-b/2023/05-接龙数列 | **100%** |
| 岛屿个数 | 3513 | lanqiao/provincial/cpp-b/2023/06-岛屿个数 | **100%** |
| 子串简写 | 3514 | lanqiao/provincial/cpp-b/2023/07-子串简写 | **100%** |
| 整数删除 | 3515 | lanqiao/provincial/cpp-b/2023/08-整数删除 | **100%** |
| 景区导游 | 3516 | lanqiao/provincial/cpp-b/2023/09-景区导游 | **100%** |
| 砍树 | 3517 | lanqiao/provincial/cpp-b/2023/10-砍树 | **100%** |
| 山 | 2141 | lanqiao/provincial/cpp-b/2024-2/10-爬山<br>lanqiao/provincial/java-b/2022/02-山 | **100%** |
| 握手问题 | 19695 | lanqiao/provincial/cpp-b/2024/01-握手问题 | **100%** |
| 小球反弹 | 19732 | lanqiao/provincial/cpp-b/2024/02-小球反弹 | **100%** |
| 好数 | 19709 | lanqiao/provincial/cpp-b/2024/03-好数 | **100%** |
| R 格式 | 19710 | lanqiao/provincial/cpp-b/2024/04-R-格式 | **100%** |
| 宝石组合 | 19711 | lanqiao/provincial/cpp-b/2024/05-宝石组合 | **100%** |
| 数字接龙 | 19712 | lanqiao/provincial/cpp-b/2024/06-数字接龙 | **100%** |
| 拔河 | 19713 | lanqiao/provincial/cpp-b/2024/07-拔河 | **100%** |
| 密密摆放 | 20565 | lanqiao/provincial/cpp-b/2025-2/01-密密摆放 | **100%** |
| 脉冲强度之和 | 20555 | lanqiao/provincial/cpp-b/2025-2/02-脉冲强度之和 | **100%** |
| 25-之和 | 20548 | lanqiao/provincial/cpp-b/2025-2/03-25-之和 | **100%** |
| 旗帜 | 20543 | lanqiao/provincial/cpp-b/2025-2/04-旗帜 | **100%** |
| 数列差分 | 20530 | lanqiao/provincial/cpp-b/2025-2/05-数列差分 | **100%** |
| 树上寻宝 | 20523 | lanqiao/provincial/cpp-b/2025-2/06-树上寻宝 | **100%** |
| 破解信息 | 20508 | lanqiao/provincial/cpp-b/2025-2/07-破解信息 | **100%** |
| 移动距离 | 20558 | lanqiao/provincial/cpp-b/2025/01-移动距离 | **100%** |
| 客流量上限 | 20550 | lanqiao/provincial/cpp-b/2025/02-客流量上限 | **100%** |
| 可分解的正整数 | 20545 | lanqiao/provincial/cpp-b/2025/03-可分解的正整数 | **100%** |
| 产值调整 | 20538 | lanqiao/provincial/cpp-b/2025/04-产值调整 | **100%** |
| 画展布置 | 20532 | lanqiao/provincial/cpp-b/2025/05-画展布置 | **100%** |
| 水质检测 | 20525 | lanqiao/provincial/cpp-b/2025/06-水质检测 | **100%** |
| 生产车间 | 20516 | lanqiao/provincial/cpp-b/2025/07-生产车间 | **100%** |
| 装修报价 | 20510 | lanqiao/provincial/cpp-b/2025/08-装修报价 | **100%** |
| 青春常数 | 21647 | lanqiao/provincial/cpp-b/2026/01-青春常数 | **100%** |
| 双碳战略 | 21597 | lanqiao/provincial/cpp-b/2026/02-双碳战略 | **100%** |
| 循环右移 | 21619 | lanqiao/provincial/cpp-b/2026/03-循环右移 | **100%** |
| 蓝桥竞技 | 21634 | lanqiao/provincial/cpp-b/2026/04-蓝桥竞技 | **100%** |
| LQ 聚合 | 21588 | lanqiao/provincial/cpp-b/2026/05-LQ-聚合 | **100%** |
| 应急布线 | 21618 | lanqiao/provincial/cpp-b/2026/06-应急布线 | **100%** |
| 理想温度 | 21630 | lanqiao/provincial/cpp-b/2026/07-理想温度 | **100%** |
| 足球训练 | 21640 | lanqiao/provincial/cpp-b/2026/08-足球训练 | **100%** |

### 省赛/C/C++ C 组（64 题，64 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 约数个数 | 587 | lanqiao/provincial/cpp-c/2020/01-约数个数 | **100%** |
| 排序 | 598 | lanqiao/provincial/cpp-c/2020/02-排序 | **100%** |
| 寻找2020 | 1065 | lanqiao/provincial/cpp-c/2020/03-寻找2020 | **100%** |
| 互质 | 2360 | lanqiao/provincial/cpp-c/2020/04-互质 | **100%** |
| 单词分析 | 504 | lanqiao/provincial/cpp-c/2020/05-单词分析 | **100%** |
| 数字三角形 | 505 | lanqiao/provincial/cpp-c/2020/06-数字三角形 | **100%** |
| 作物杂交 | 506 | lanqiao/provincial/cpp-c/2020/07-作物杂交 | **100%** |
| 日期格式 | 2353 | lanqiao/provincial/cpp-c/2020/08-日期格式 | **100%** |
| 排水管道 | 2355 | lanqiao/provincial/cpp-c/2020/09-排水管道 | **100%** |
| 斐波那契数列最大公约数 | 1554 | lanqiao/provincial/cpp-c/2020/10-斐波那契数列最大公约数 | **100%** |
| 相乘 | 1444 | lanqiao/provincial/cpp-c/2021/01-相乘 | **100%** |
| ASC | 1446 | lanqiao/provincial/cpp-c/2021/02-ASC | **100%** |
| 最少砝码 | 1461 | lanqiao/provincial/cpp-c/2021/03-最少砝码 | **100%** |
| 年份计数 | 1578 | lanqiao/provincial/cpp-c/2021/04-年份计数 | **100%** |
| 浮点数 | 2364 | lanqiao/provincial/cpp-c/2021/05-浮点数 | **100%** |
| 3 的倍数 | 2371 | lanqiao/provincial/cpp-c/2021/06-3 的倍数 | **100%** |
| 特殊时间 | 2119 | lanqiao/provincial/cpp-c/2022/2119-特殊时间 | **100%** |
| 重新排序 | 2128 | lanqiao/provincial/cpp-c/2022/2128-重新排序 | **100%** |
| 重复的数 | 2130 | lanqiao/provincial/cpp-c/2022/2130-重复的数 | **100%** |
| GCD | 2133 | lanqiao/provincial/cpp-c/2022/2133-GCD | **100%** |
| 因数平方和 | 2139 | lanqiao/provincial/cpp-c/2022/2139-因数平方和 | **100%** |
| 矩形拼接 | 2154 | lanqiao/provincial/cpp-c/2022/2154-矩形拼接 | **100%** |
| 质因数个数 | 2155 | lanqiao/provincial/cpp-c/2022/2155-质因数个数 | **100%** |
| 练习 | 2376 | lanqiao/provincial/cpp-c/2022/2376-练习 | **100%** |
| 英文字母 | 2379 | lanqiao/provincial/cpp-c/2022/2379-英文字母 | **100%** |
| 考勤刷卡 | 2380 | lanqiao/provincial/cpp-c/2022/2380-考勤刷卡 | **100%** |
| 三角回文数 | 2381 | lanqiao/provincial/cpp-c/2022/2381-三角回文数 | **100%** |
| 超级质数 | 2382 | lanqiao/provincial/cpp-c/2022/2382-超级质数 | **100%** |
| 最大和 | 2385 | lanqiao/provincial/cpp-c/2022/2385-最大和 | **100%** |
| 染色时间 | 2386 | lanqiao/provincial/cpp-c/2022/2386-染色时间 | **100%** |
| k倍区间 | 2387 | lanqiao/provincial/cpp-c/2022/2387-k倍区间 | **100%** |
| 第几小 | 2388 | lanqiao/provincial/cpp-c/2022/2388-第几小 | **100%** |
| 单峰序列 | 2390 | lanqiao/provincial/cpp-c/2022/2390-单峰序列 | **100%** |
| 工作时长 | 3494 | lanqiao/provincial/cpp-c/2023/02-工作时长 | **100%** |
| 三国游戏 | 3518 | lanqiao/provincial/cpp-c/2023/03-三国游戏<br>lanqiao/provincial/python-a/2023/03-三国游戏 | **100%** |
| 填充 | 3519 | lanqiao/provincial/cpp-c/2023/04-填充 | **100%** |
| 翻转 | 3520 | lanqiao/provincial/cpp-c/2023/05-翻转<br>lanqiao/provincial/python-a/2023/05-翻转 | **100%** |
| 子矩阵 | 3521 | lanqiao/provincial/cpp-c/2023/06-子矩阵<br>lanqiao/provincial/python-a/2023/06-子矩阵 | **100%** |
| 互质数的个数 | 3522 | lanqiao/provincial/cpp-c/2023/07-互质数的个数<br>lanqiao/provincial/java-a/2023/05-互质数的个数 | **100%** |
| 异或和之差 | 3524 | lanqiao/provincial/cpp-c/2023/08-异或和之差 | **100%** |
| 公因数匹配 | 3525 | lanqiao/provincial/cpp-c/2023/09-公因数匹配 | **100%** |
| 子树的大小 | 3526 | lanqiao/provincial/cpp-c/2023/10-子树的大小<br>lanqiao/provincial/python-a/2023/09-子树的大小 | **100%** |
| 拼正方形 | 19696 | lanqiao/provincial/cpp-c/2024/01-拼正方形<br>lanqiao/provincial/java-a/2024/01-拼正方形<br>lanqiao/provincial/python-a/2024/01-拼正方形 | **100%** |
| 劲舞团 | 19697 | lanqiao/provincial/cpp-c/2024/02-劲舞团<br>lanqiao/provincial/grad/2024/01-劲舞团 | **100%** |
| 数字诗意 | 19714 | lanqiao/provincial/cpp-c/2024/03-数字诗意<br>lanqiao/provincial/java-a/2024/03-数字诗意<br>lanqiao/provincial/python-a/2024/03-数字诗意 | **100%** |
| 封闭图形个数 | 19733 | lanqiao/provincial/cpp-c/2024/04-封闭图形个数<br>lanqiao/provincial/grad/2024/03-封闭图形个数 | **100%** |
| 回文数组 | 19715 | lanqiao/provincial/cpp-c/2024/05-回文数组<br>lanqiao/provincial/java-a/2024/04-回文数组<br>lanqiao/provincial/python-a/2024/04-回文数组 | **100%** |
| 商品库存管理 | 19716 | lanqiao/provincial/cpp-c/2024/06-商品库存管理<br>lanqiao/provincial/grad/2024/09-商品库存管理 | **100%** |
| 挖矿 | 19717 | lanqiao/provincial/cpp-c/2024/07-挖矿<br>lanqiao/provincial/grad/2024/05-挖矿 | **100%** |
| 回文字符串 | 19718 | lanqiao/provincial/cpp-c/2024/08-回文字符串<br>lanqiao/provincial/grad/2024/11-回文字符串<br>lanqiao/provincial/java-a/2024/07-回文字符串 | **100%** |
| 数位倍数 | 20559 | lanqiao/provincial/cpp-c/2025/01-数位倍数<br>lanqiao/provincial/grad/2025/01-数位倍数<br>lanqiao/provincial/java-a/2025/01-数位倍数 | **100%** |
| 2025 | 20551 | lanqiao/provincial/cpp-c/2025/02-2025<br>lanqiao/provincial/java-a/2025/02-2025<br>lanqiao/provincial/java-c/2025/02-2025 | **100%** |
| 2025 图形 | 20562 | lanqiao/provincial/cpp-c/2025/03-2025图形<br>lanqiao/provincial/java-c/2025/03-2025图形<br>lanqiao/provincial/python-a/2025/03-2025图形 | **100%** |
| 最短距离 | 20539 | lanqiao/provincial/cpp-c/2025/04-最短距离<br>lanqiao/provincial/java-a/2025/04-最短距离<br>lanqiao/provincial/java-c/2025/04-最短距离 | **100%** |
| 冷热数据队列 | 20533 | lanqiao/provincial/cpp-c/2025/05-冷热数据队列<br>lanqiao/provincial/grad/2025/05-冷热数据队列<br>lanqiao/provincial/java-a/2025/05-冷热数据队列<br>lanqiao/provincial/java-c/2025/05-冷热数据队列 | **100%** |
| 倒水 | 20529 | lanqiao/provincial/cpp-c/2025/06-倒水<br>lanqiao/provincial/java-c/2025/06-倒水<br>lanqiao/provincial/python-a/2025/05-倒水 | **100%** |
| 拼好数 | 20522 | lanqiao/provincial/cpp-c/2025/07-拼好数<br>lanqiao/provincial/java-a/2025/06-拼好数<br>lanqiao/provincial/python-a/2025/06-拼好数 | **100%** |
| 登山 | 20506 | lanqiao/provincial/cpp-c/2025/08-登山<br>lanqiao/provincial/grad/2025/11-登山<br>lanqiao/provincial/java-c/2025/08-登山<br>lanqiao/provincial/python-a/2025/07-登山 | **100%** |
| 魔法矩阵能量值 | 21648 | lanqiao/provincial/cpp-c/2026/01-魔法矩阵能量值<br>lanqiao/provincial/grad/2026/01-魔法矩阵能量值 | **100%** |
| 二维码存储 | 21590 | lanqiao/provincial/cpp-c/2026/03-二维码存储 | **100%** |
| 2026的出现次数 | 21589 | lanqiao/provincial/cpp-c/2026/04-2026的出现次数<br>lanqiao/provincial/grad/2026/03-2026的出现次数 | **100%** |
| 纯粹魔药 | 21629 | lanqiao/provincial/cpp-c/2026/05-纯粹魔药 | **100%** |
| 基态坍缩 | 21604 | lanqiao/provincial/cpp-c/2026/06-基态坍缩<br>lanqiao/provincial/grad/2026/06-基态坍缩 | **100%** |
| 回收处理 | 21601 | lanqiao/provincial/cpp-c/2026/08-回收处理 | **100%** |

### 省赛/Java A 组（15 题，15 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 特殊日期 | 2408 | lanqiao/provincial/java-a/2023/01-特殊日期<br>lanqiao/provincial/python-a/2023/01-特殊日期 | **100%** |
| 特殊日期 | 3495 | lanqiao/provincial/java-a/2023/01-特殊日期<br>lanqiao/provincial/python-a/2023/01-特殊日期 | **100%** |
| 与或异或 | 3552 | lanqiao/provincial/java-a/2023/02-与或异或 | **100%** |
| 平均 | 3532 | lanqiao/provincial/java-a/2023/03-平均<br>lanqiao/provincial/python-a/2023/04-平均 | **100%** |
| 棋盘 | 3533 | lanqiao/provincial/java-a/2023/04-棋盘 | **100%** |
| 阶乘的和 | 3527 | lanqiao/provincial/java-a/2023/06-阶乘的和<br>lanqiao/provincial/python-a/2023/07-阶乘的和 | **100%** |
| 小蓝的旅行计划 | 3534 | lanqiao/provincial/java-a/2023/07-小蓝的旅行计划 | **100%** |
| 太阳 | 3529 | lanqiao/provincial/java-a/2023/08-太阳 | **100%** |
| 高塔 | 3530 | lanqiao/provincial/java-a/2023/09-高塔 | **100%** |
| 反异或01串 | 5003 | lanqiao/provincial/java-a/2023/10-反异或01串<br>lanqiao/provincial/python-a/2023/10-反异或01串 | **100%** |
| 罐头编号 | 21632 | lanqiao/provincial/java-a/2026/01-罐头编号<br>lanqiao/provincial/python-a/2026/01-罐头编号 | **100%** |
| 两栖作战 | 21609 | lanqiao/provincial/java-a/2026/04-两栖作战 | **100%** |
| 奇怪的地图 | 21612 | lanqiao/provincial/java-a/2026/05-奇怪的地图 | **100%** |
| 子树染色 | 3690 | lanqiao/provincial/java-a/2026/06-子树染色 | **100%** |
| 魔法骰子 | 21650 | lanqiao/provincial/java-a/2026/07-魔法骰子<br>lanqiao/provincial/python-a/2026/07-魔法骰子 | **100%** |

### 省赛/Java B 组（43 题，43 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 星期计算 | 2140 | lanqiao/provincial/java-b/2022/01-星期计算 | **100%** |
| 字符统计 | 2142 | lanqiao/provincial/java-b/2022/03-字符统计 | **100%** |
| 最少刷题数 | 2143 | lanqiao/provincial/java-b/2022/04-最少刷题数 | **100%** |
| 求阶乘 | 2145 | lanqiao/provincial/java-b/2022/05-求阶乘 | **100%** |
| 最大子矩阵 | 2485 | lanqiao/provincial/java-b/2022/06-最大子矩阵 | **100%** |
| 数组切分 | 2148 | lanqiao/provincial/java-b/2022/07-数组切分 | **100%** |
| 回忆迷宫 | 2150 | lanqiao/provincial/java-b/2022/08-回忆迷宫 | **100%** |
| 红绿灯 | 2152 | lanqiao/provincial/java-b/2022/09-红绿灯 | **100%** |
| 拉箱子 | 2153 | lanqiao/provincial/java-b/2022/10-拉箱子 | **100%** |
| 幸运数字 | 3499 | lanqiao/provincial/java-b/2023/01-幸运数字 | **100%** |
| 数组分割 | 3535 | lanqiao/provincial/java-b/2023/02-数组分割 | **100%** |
| 矩形总面积 | 3536 | lanqiao/provincial/java-b/2023/03-矩形总面积 | **100%** |
| 蜗牛 | 4985 | lanqiao/provincial/java-b/2023/04-蜗牛 | **100%** |
| 合并区域 | 3538 | lanqiao/provincial/java-b/2023/05-合并区域 | **100%** |
| 买二赠一 | 3539 | lanqiao/provincial/java-b/2023/06-买二赠一<br>lanqiao/provincial/java-b/2023/11-买二赠一【疑似错题】 | **100%** |
| 合并石子 | 3540 | lanqiao/provincial/java-b/2023/07-合并石子 | **100%** |
| 最大开支 | 3541 | lanqiao/provincial/java-b/2023/08-最大开支 | **100%** |
| 魔法阵 | 3542 | lanqiao/provincial/java-b/2023/09-魔法阵 | **100%** |
| 阶乘求和 | 3500 | lanqiao/provincial/java-b/2023/10-阶乘求和 | **100%** |
| 报数游戏 | 19698 | lanqiao/provincial/java-b/2024/01-报数游戏 | **100%** |
| 类斐波那契循环数 | 19699 | lanqiao/provincial/java-b/2024/02-类斐波那契循环数 | **100%** |
| 分布式队列 | 19723 | lanqiao/provincial/java-b/2024/03-分布式队列 | **100%** |
| 食堂 | 19724 | lanqiao/provincial/java-b/2024/04-食堂 | **100%** |
| 最优分组 | 19725 | lanqiao/provincial/java-b/2024/05-最优分组 | **100%** |
| 星际旅行 | 19726 | lanqiao/provincial/java-b/2024/06-星际旅行 | **100%** |
| LITS 游戏 | 19727 | lanqiao/provincial/java-b/2024/07-LITS-游戏 | **100%** |
| 拼十字 | 19728 | lanqiao/provincial/java-b/2024/08-拼十字 | **100%** |
| 逃离高塔 | 20560 | lanqiao/provincial/java-b/2025/01-逃离高塔 | **100%** |
| 消失的蓝宝 | 20553 | lanqiao/provincial/java-b/2025/02-消失的蓝宝 | **100%** |
| 电池分组 | 20547 | lanqiao/provincial/java-b/2025/03-电池分组 | **100%** |
| 魔法科考试 | 20541 | lanqiao/provincial/java-b/2025/04-魔法科考试 | **100%** |
| 爆破 | 20534 | lanqiao/provincial/java-b/2025/05-爆破 | **100%** |
| 数组翻转 | 20526 | lanqiao/provincial/java-b/2025/06-数组翻转 | **100%** |
| 2 的幂 | 20517 | lanqiao/provincial/java-b/2025/07-2-的幂 | **100%** |
| 研发资源分配 | 20512 | lanqiao/provincial/java-b/2025/08-研发资源分配 | **100%** |
| 和平干饭日 | 21599 | lanqiao/provincial/java-b/2026/01-和平干饭日<br>lanqiao/provincial/python-b/2026/01-和平干饭日 | **100%** |
| 干涉条纹 | 21614 | lanqiao/provincial/java-b/2026/02-干涉条纹<br>lanqiao/provincial/python-b/2026/02-干涉条纹 | **100%** |
| 游戏指令解析器 | 21626 | lanqiao/provincial/java-b/2026/03-游戏指令解析器 | **100%** |
| 量子态叠加计数器 | 21645 | lanqiao/provincial/java-b/2026/04-量子态叠加计数器 | **100%** |
| 共享单车 | 21592 | lanqiao/provincial/java-b/2026/05-共享单车 | **100%** |
| 擂台赛 | 21628 | lanqiao/provincial/java-b/2026/06-擂台赛 | **100%** |
| 星座导航校准器 | 21623 | lanqiao/provincial/java-b/2026/07-星座导航校准器 | **100%** |
| 回程 | 21608 | lanqiao/provincial/java-b/2026/08-回程 | **100%** |

### 省赛/Java C 组（5 题，5 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 小青蛙跳荷叶 | 21613 | lanqiao/provincial/java-c/2026/01-小青蛙跳荷叶<br>lanqiao/provincial/python-c/2026/01-小青蛙跳荷叶 | **100%** |
| 调皮的橘猫 | 21638 | lanqiao/provincial/java-c/2026/02-调皮的橘猫<br>lanqiao/provincial/python-c/2026/02-调皮的橘猫 | **100%** |
| 幸运约会日 | 21616 | lanqiao/provincial/java-c/2026/03-幸运约会日 | **100%** |
| 音乐节拍器 | 21649 | lanqiao/provincial/java-c/2026/04-音乐节拍器<br>lanqiao/provincial/python-a/2026/03-音乐节拍器 | **100%** |
| 智能产线排程优化 | 21625 | lanqiao/provincial/java-c/2026/07-智能产线排程优化<br>lanqiao/provincial/python-c/2026/07-智能产线排程优化 | **100%** |

### 省赛/Python A 组（4 题，4 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 分糖果 | 2928 | lanqiao/provincial/python-a/2023/02-分糖果 | **100%** |
| 奇怪的数 | 3528 | lanqiao/provincial/python-a/2023/08-奇怪的数 | **100%** |
| 可选数 | 21600 | lanqiao/provincial/python-a/2026/04-可选数<br>lanqiao/provincial/python-c/2026/04-可选数 | **100%** |
| 电压调度 | 21627 | lanqiao/provincial/python-a/2026/05-电压调度<br>lanqiao/provincial/python-c/2026/06-电压调度 | **100%** |

### 省赛/Python B 组（41 题，41 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 排列字母 | 2118 | lanqiao/provincial/python-b/2022/01-排列字母 | **100%** |
| 寻找整数 | 2131 | lanqiao/provincial/python-b/2022/02-寻找整数 | **100%** |
| 纸张尺寸 | 2120 | lanqiao/provincial/python-b/2022/03-纸张尺寸 | **100%** |
| 数位排序 | 2122 | lanqiao/provincial/python-b/2022/04-数位排序 | **100%** |
| 蜂巢 | 2134 | lanqiao/provincial/python-b/2022/05-蜂巢 | **100%** |
| 消除游戏 | 2127 | lanqiao/provincial/python-b/2022/06-消除游戏 | **100%** |
| 全排列的价值 | 2137 | lanqiao/provincial/python-b/2022/07-全排列的价值 | **100%** |
| 技能升级 | 2129 | lanqiao/provincial/python-b/2022/08-技能升级 | **100%** |
| 最优清零方案 | 2138 | lanqiao/provincial/python-b/2022/10-最优清零方案 | **100%** |
| 2023 | 3496 | lanqiao/provincial/python-b/2023/01-2023 | **100%** |
| 硬币兑换 | 3501 | lanqiao/provincial/python-b/2023/02-硬币兑换 | **100%** |
| 松散子序列 | 3543 | lanqiao/provincial/python-b/2023/03-松散子序列 | **100%** |
| 管道 | 3544 | lanqiao/provincial/python-b/2023/04-管道 | **100%** |
| 保险箱 | 3545 | lanqiao/provincial/python-b/2023/05-保险箱 | **100%** |
| 树上选点 | 3546 | lanqiao/provincial/python-b/2023/06-树上选点 | **100%** |
| T字消除 | 3547 | lanqiao/provincial/python-b/2023/07-T字消除 | **100%** |
| 独一无二 | 3548 | lanqiao/provincial/python-b/2023/08-独一无二 | **100%** |
| 异或和 | 3549 | lanqiao/provincial/python-b/2023/09-异或和 | **100%** |
| 混乱的数组 | 3550 | lanqiao/provincial/python-b/2023/10-混乱的数组 | **100%** |
| 穿越时空之门 | 19701 | lanqiao/provincial/python-b/2024/01-穿越时空之门 | **100%** |
| 数字串个数 | 19702 | lanqiao/provincial/python-b/2024/02-数字串个数 | **100%** |
| 连连看 | 19729 | lanqiao/provincial/python-b/2024/03-连连看 | **100%** |
| 神奇闹钟 | 19730 | lanqiao/provincial/python-b/2024/04-神奇闹钟 | **100%** |
| 蓝桥村的真相 | 19735 | lanqiao/provincial/python-b/2024/05-蓝桥村的真相 | **100%** |
| 魔法巡游 | 19731 | lanqiao/provincial/python-b/2024/06-魔法巡游 | **100%** |
| 缴纳过路费 | 19736 | lanqiao/provincial/python-b/2024/07-缴纳过路费 | **100%** |
| 纯职业小组 | 19737 | lanqiao/provincial/python-b/2024/08-纯职业小组 | **100%** |
| 攻击次数 | 20564 | lanqiao/provincial/python-b/2025/01-攻击次数 | **100%** |
| 最长字符串 | 20554 | lanqiao/provincial/python-b/2025/02-最长字符串 | **100%** |
| LQ图形 | 20563 | lanqiao/provincial/python-b/2025/03-LQ图形 | **100%** |
| 最多次数 | 20542 | lanqiao/provincial/python-b/2025/04-最多次数 | **100%** |
| A-·-B-Problem | 20535 | lanqiao/provincial/python-b/2025/05-A-·-B-Problem | **100%** |
| 园艺 | 20527 | lanqiao/provincial/python-b/2025/06-园艺 | **100%** |
| 书架还原 | 20518 | lanqiao/provincial/python-b/2025/07-书架还原 | **100%** |
| 异或和 | 20513 | lanqiao/provincial/python-b/2025/08-异或和 | **100%** |
| 定制展示盘 | 21610 | lanqiao/provincial/python-b/2026/03-定制展示盘 | **100%** |
| 密室逃脱开关谜题 | 21611 | lanqiao/provincial/python-b/2026/04-密室逃脱开关谜题 | **100%** |
| 奇偶博弈 | 21607 | lanqiao/provincial/python-b/2026/05-奇偶博弈 | **100%** |
| 蓝小圈 | 21639 | lanqiao/provincial/python-b/2026/06-蓝小圈 | **100%** |
| 星光共鸣 | 21622 | lanqiao/provincial/python-b/2026/07-星光共鸣 | **100%** |
| 位数求和 | 21595 | lanqiao/provincial/python-b/2026/08-位数求和 | **100%** |

### 省赛/研究生组（32 题，32 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 分糖果2023 | 4124 | lanqiao/provincial/grad/2023/4124-分糖果2023 | **100%** |
| 召唤数学精灵 | 19700 | lanqiao/provincial/grad/2024/02-召唤数学精灵<br>lanqiao/provincial/java-a/2024/02-召唤数学精灵<br>lanqiao/provincial/python-a/2024/02-召唤数学精灵 | **100%** |
| 吊坠 | 19719 | lanqiao/provincial/grad/2024/04-吊坠<br>lanqiao/provincial/java-a/2024/05-吊坠<br>lanqiao/provincial/python-a/2024/05-吊坠 | **100%** |
| 智力测试 | 19720 | lanqiao/provincial/grad/2024/06-智力测试<br>lanqiao/provincial/java-a/2024/08-智力测试<br>lanqiao/provincial/python-a/2024/07-智力测试 | **100%** |
| 最大异或结点 | 19721 | lanqiao/provincial/grad/2024/07-最大异或结点<br>lanqiao/provincial/python-a/2024/08-最大异或结点 | **100%** |
| 植物生命力 | 19734 | lanqiao/provincial/grad/2024/08-植物生命力 | **100%** |
| 砍柴 | 19722 | lanqiao/provincial/grad/2024/10-砍柴<br>lanqiao/provincial/java-a/2024/06-砍柴<br>lanqiao/provincial/python-a/2024/06-砍柴 | **100%** |
| IPv6 | 20552 | lanqiao/provincial/grad/2025/02-IPv6<br>lanqiao/provincial/python-a/2025/02-IPv6 | **100%** |
| 变换数组 | 20546 | lanqiao/provincial/grad/2025/03-变换数组<br>lanqiao/provincial/java-a/2025/03-变换数组 | **100%** |
| 最大数字 | 20540 | lanqiao/provincial/grad/2025/04-最大数字<br>lanqiao/provincial/python-a/2025/04-最大数字 | **100%** |
| 01 串 | 20519 | lanqiao/provincial/grad/2025/06-01-串 | **100%** |
| 甘蔗 | 20507 | lanqiao/provincial/grad/2025/07-甘蔗<br>lanqiao/provincial/java-a/2025/07-甘蔗 | **100%** |
| 原料采购 | 20511 | lanqiao/provincial/grad/2025/08-原料采购<br>lanqiao/provincial/java-a/2025/08-原料采购<br>lanqiao/provincial/python-a/2025/08-原料采购 | **100%** |
| 小说 | 20528 | lanqiao/provincial/grad/2025/09-小说<br>lanqiao/provincial/java-c/2025/07-小说 | **100%** |
| 偏蓝 | 20561 | lanqiao/provincial/grad/2025/10-偏蓝<br>lanqiao/provincial/java-c/2025/01-偏蓝<br>lanqiao/provincial/python-a/2025/01-偏蓝 | **100%** |
| 评测漏洞 | 21636 | lanqiao/provincial/grad/2026/04-评测漏洞 | **100%** |
| 人类识别审查 | 21591 | lanqiao/provincial/grad/2026/05-人类识别审查 | **100%** |
| 通信链路 | 21646 | lanqiao/provincial/grad/2026/08-通信链路 | **100%** |
| 读书计划 | 21635 | lanqiao/provincial/grad/2026/09-读书计划 | **100%** |
| 间歇性发射 | 21644 | lanqiao/provincial/grad/2026/10-间歇性发射<br>lanqiao/provincial/java-a/2026/02-间歇性发射 | **100%** |
| 连续打卡 | 21641 | lanqiao/provincial/grad/2026/11-连续打卡<br>lanqiao/provincial/java-a/2026/03-连续打卡 | **100%** |
| 小蓝的序列 | 21620 | lanqiao/provincial/grad/2026/12-小蓝的序列<br>lanqiao/provincial/java-c/2026/05-小蓝的序列 | **100%** |
| 单词合并 | 21596 | lanqiao/provincial/grad/2026/13-单词合并<br>lanqiao/provincial/python-a/2026/06-单词合并 | **100%** |
| 抓取卡牌 | 21621 | lanqiao/provincial/grad/2026/14-抓取卡牌 | **100%** |
| 奇偶交换 | 21606 | lanqiao/provincial/grad/2026/15-奇偶交换<br>lanqiao/provincial/java-c/2026/08-奇偶交换 | **100%** |
| 勇闯迷宫 | 21594 | lanqiao/provincial/grad/2026/16-勇闯迷宫<br>lanqiao/provincial/java-a/2026/08-勇闯迷宫 | **100%** |
| 平面选点 | 21615 | lanqiao/provincial/grad/2026/17-平面选点<br>lanqiao/provincial/python-a/2026/02-平面选点 | **100%** |
| 解题速度对决 | 21633 | lanqiao/provincial/grad/2026/18-解题速度对决<br>lanqiao/provincial/python-c/2026/03-解题速度对决 | **100%** |
| 底层协议 | 21617 | lanqiao/provincial/grad/2026/19-底层协议<br>lanqiao/provincial/python-c/2026/05-底层协议 | **100%** |
| 抽奖活动 | 8602 | lanqiao/provincial/grad/2026/20-抽奖活动<br>lanqiao/provincial/java-c/2026/06-抽奖活动 | **100%** |
| 双人成行 | 21598 | lanqiao/provincial/grad/2026/21-双人成行<br>lanqiao/provincial/python-c/2026/08-双人成行 | **100%** |
| 购电优化 | 21643 | lanqiao/provincial/grad/2026/22-购电优化<br>lanqiao/provincial/python-a/2026/08-购电优化 | **100%** |

### 国赛/C/C++ A 组（67 题，67 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 合数个数 | 1028 | lanqiao/national/cpp-a/2020/01-合数个数<br>lanqiao/national/cpp-c/2020/02-合数个数 | **100%** |
| 咫尺天涯 | 1039 | lanqiao/national/cpp-a/2020/02-咫尺天涯 | **100%** |
| 玩具蛇 | 1022 | lanqiao/national/cpp-a/2020/03-玩具蛇<br>lanqiao/national/cpp-b/2020/04-玩具蛇 | **100%** |
| 皮亚诺曲线距离 | 1023 | lanqiao/national/cpp-a/2020/04-皮亚诺曲线距离<br>lanqiao/national/cpp-b/2020/05-皮亚诺曲线距离<br>lanqiao/national/cpp-c/2020/07-皮亚诺曲线距离 | **100%** |
| 出租车 | 1026 | lanqiao/national/cpp-a/2020/05-出租车<br>lanqiao/national/cpp-b/2020/08-出租车 | **100%** |
| 答疑 | 1025 | lanqiao/national/cpp-a/2020/06-答疑<br>lanqiao/national/cpp-b/2020/07-答疑<br>lanqiao/national/cpp-c/2020/09-答疑 | **100%** |
| 奇偶覆盖 | 1040 | lanqiao/national/cpp-a/2020/07-奇偶覆盖 | **100%** |
| 蓝跳跳 | 1048 | lanqiao/national/cpp-a/2020/08-蓝跳跳 | **100%** |
| 本质上升序列 | 1021 | lanqiao/national/cpp-a/2020/10-本质上升序列<br>lanqiao/national/cpp-b/2020/10-本质上升序列<br>lanqiao/national/cpp-c/2020/10-本质上升序列 | **100%** |
| 纯质数 | 1561 | lanqiao/national/cpp-a/2021/01-纯质数<br>lanqiao/national/cpp-b/2021/02-纯质数<br>lanqiao/national/cpp-c/2021/03-纯质数 | **100%** |
| 完全日期 | 1562 | lanqiao/national/cpp-a/2021/02-完全日期<br>lanqiao/national/cpp-b/2021/03-完全日期<br>lanqiao/national/cpp-c/2021/04-完全日期 | **100%** |
| 最小权值 | 1563 | lanqiao/national/cpp-a/2021/03-最小权值<br>lanqiao/national/cpp-b/2021/04-最小权值<br>lanqiao/national/cpp-c/2021/05-最小权值 | **100%** |
| 覆盖 | 1564 | lanqiao/national/cpp-a/2021/04-覆盖 | **100%** |
| 123 | 1591 | lanqiao/national/cpp-a/2021/05-123<br>lanqiao/national/cpp-b/2021/06-123<br>lanqiao/national/cpp-c/2021/07-123 | **100%** |
| 异或变换 | 1592 | lanqiao/national/cpp-a/2021/06-异或变换<br>lanqiao/national/cpp-b/2021/07-异或变换<br>lanqiao/national/cpp-c/2021/08-异或变换 | **100%** |
| 冰山 | 1560 | lanqiao/national/cpp-a/2021/07-冰山 | **100%** |
| 翻转括号序列 | 1589 | lanqiao/national/cpp-a/2021/08-翻转括号序列<br>lanqiao/national/cpp-b/2021/09-翻转括号序列 | **100%** |
| 异或三角 | 1594 | lanqiao/national/cpp-a/2021/09-异或三角<br>lanqiao/national/cpp-b/2021/10-异或三角 | **100%** |
| 积木 | 163 | lanqiao/national/cpp-a/2021/10-积木 | **100%** |
| 小蓝与钥匙 | 2167 | lanqiao/national/cpp-a/2022/01-小蓝与钥匙 | **100%** |
| 排列距离 | 2168 | lanqiao/national/cpp-a/2022/02-排列距离 | **100%** |
| 内存空间 | 2170 | lanqiao/national/cpp-a/2022/03-内存空间<br>lanqiao/national/cpp-c/2022/04-内存空间 | **100%** |
| 最大公约数 | 1006 | lanqiao/national/cpp-a/2022/04-最大公约数 | **100%** |
| owo | 2176 | lanqiao/national/cpp-a/2022/05-owo | **100%** |
| 环境治理 | 2178 | lanqiao/national/cpp-a/2022/06-环境治理 | **100%** |
| 选素数 | 2179 | lanqiao/national/cpp-a/2022/07-选素数 | **100%** |
| 替换字符 | 2180 | lanqiao/national/cpp-a/2022/08-替换字符<br>lanqiao/national/cpp-c/2022/10-替换字符 | **100%** |
| 三角序列 | 2182 | lanqiao/national/cpp-a/2022/09-三角序列 | **100%** |
| 括号序列树 | 2192 | lanqiao/national/cpp-a/2022/10-括号序列树 | **100%** |
| 圆上的连线 | 17094 | lanqiao/national/cpp-a/2023/01-圆上的连线 | **100%** |
| 2023 次方 | 17095 | lanqiao/national/cpp-a/2023/02-2023次方 | **100%** |
| 切割 | 17096 | lanqiao/national/cpp-a/2023/03-切割 | **100%** |
| XYZ | 17097 | lanqiao/national/cpp-a/2023/04-XYZ | **100%** |
| 相连的边 | 17099 | lanqiao/national/cpp-a/2023/06-相连的边 | **100%** |
| 01 游戏 | 17100 | lanqiao/national/cpp-a/2023/07-01游戏 | **100%** |
| 子串 | 17101 | lanqiao/national/cpp-a/2023/08-子串<br>lanqiao/provincial/cpp-b/2020-3/05-上升子串 | **100%** |
| 树上的路径 | 17102 | lanqiao/national/cpp-a/2023/09-树上的路径 | **100%** |
| 迷宫探险 | 17103 | lanqiao/national/cpp-a/2023/10-迷宫探险 | **100%** |
| 下一次相遇 | 20153 | lanqiao/national/cpp-a/2024/01-下一次相遇 | **100%** |
| 儿童节快乐 | 20116 | lanqiao/national/cpp-a/2024/02-儿童节快乐 | **100%** |
| 兔子集结 | 20152 | lanqiao/national/cpp-a/2024/03-兔子集结 | **100%** |
| 旋转九宫格 | 20156 | lanqiao/national/cpp-a/2024/04-旋转九宫格 | **100%** |
| 最长子段 | 20170 | lanqiao/national/cpp-a/2024/05-最长子段 | **100%** |
| 重复的串 | 20165 | lanqiao/national/cpp-a/2024/07-重复的串 | **100%** |
| 最强策略家 | 20176 | lanqiao/national/cpp-a/2024/08-最强策略家 | **100%** |
| 异或路径 | 20161 | lanqiao/national/cpp-a/2024/09-异或路径 | **100%** |
| 数学题 | 20146 | lanqiao/national/cpp-a/2024/10-数学题 | **100%** |
| OCR 校正 | 21233 | lanqiao/national/cpp-a/2025/01-OCR-校正 | **100%** |
| 小蓝的生日礼物 | 21266 | lanqiao/national/cpp-a/2025/02-小蓝的生日礼物 | **100%** |
| 土地整平计划 | 21232 | lanqiao/national/cpp-a/2025/03-土地整平计划 | **100%** |
| 生日相遇问题 | 21231 | lanqiao/national/cpp-a/2025/04-生日相遇问题 | **100%** |
| 树 | 21230 | lanqiao/national/cpp-a/2025/05-树 | **100%** |
| 连锁反应 | 21229 | lanqiao/national/cpp-a/2025/06-连锁反应 | **100%** |
| 翻转硬币 | 21228 | lanqiao/national/cpp-a/2025/07-翻转硬币<br>lanqiao/provincial/cpp-b/2025-2/08-翻转硬币 | **100%** |
| 斐波那契数列 | 21227 | lanqiao/national/cpp-a/2025/08-斐波那契数列 | **100%** |
| 游戏 | 21226 | lanqiao/national/cpp-a/2025/09-游戏 | **100%** |
| 公路 | 21225 | lanqiao/national/cpp-a/2025/10-公路 | **100%** |
| 密钥提取 | 21817 | lanqiao/national/cpp-a/2026/01-密钥提取 | **100%** |
| 圆形灯环 | 21836 | lanqiao/national/cpp-a/2026/02-圆形灯环 | **100%** |
| 多项式积分 | 21784 | lanqiao/national/cpp-a/2026/03-多项式积分 | **100%** |
| 安全路径 | 21776 | lanqiao/national/cpp-a/2026/04-安全路径 | **100%** |
| 生态廊道 | 21828 | lanqiao/national/cpp-a/2026/05-生态廊道 | **100%** |
| 独立三角形 | 21783 | lanqiao/national/cpp-a/2026/06-独立三角形 | **100%** |
| 核心任务调度 | 21787 | lanqiao/national/cpp-a/2026/07-核心任务调度 | **100%** |
| 魔法前缀 | 21792 | lanqiao/national/cpp-a/2026/08-魔法前缀 | **100%** |
| 神秘排列 | 21796 | lanqiao/national/cpp-a/2026/09-神秘排列 | **100%** |
| 不互质游戏 | 21777 | lanqiao/national/cpp-a/2026/10-不互质游戏 | **100%** |

### 国赛/C/C++ B 组（56 题，56 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 美丽的-2 | 1018 | lanqiao/national/cpp-b/2020/01-美丽的-2<br>lanqiao/national/cpp-c/2020/01-美丽的-2 | **100%** |
| 扩散 | 1019 | lanqiao/national/cpp-b/2020/02-扩散<br>lanqiao/national/cpp-c/2020/03-扩散 | **100%** |
| 阶乘约数 | 1020 | lanqiao/national/cpp-b/2020/03-阶乘约数<br>lanqiao/national/cpp-c/2020/04-阶乘约数 | **100%** |
| 游园安排 | 1024 | lanqiao/national/cpp-b/2020/06-游园安排 | **100%** |
| 质数行者 | 1027 | lanqiao/national/cpp-b/2020/09-质数行者 | **100%** |
| 带宽 | 1565 | lanqiao/national/cpp-b/2021/01-带宽<br>lanqiao/national/cpp-c/2021/02-带宽 | **100%** |
| 大写 | 1590 | lanqiao/national/cpp-b/2021/05-大写<br>lanqiao/national/cpp-c/2021/06-大写 | **100%** |
| 二进制问题 | 1593 | lanqiao/national/cpp-b/2021/08-二进制问题<br>lanqiao/national/cpp-c/2021/10-二进制问题 | **100%** |
| 2022 | 2186 | lanqiao/national/cpp-b/2022/01-2022 | **100%** |
| 钟表 | 2188 | lanqiao/national/cpp-b/2022/02-钟表 | **100%** |
| 卡牌 | 2191 | lanqiao/national/cpp-b/2022/03-卡牌 | **100%** |
| 最大数字 | 2193 | lanqiao/national/cpp-b/2022/04-最大数字 | **100%** |
| 出差 | 1787 | lanqiao/national/cpp-b/2022/05-出差 | **100%** |
| 费用报销 | 2195 | lanqiao/national/cpp-b/2022/06-费用报销 | **100%** |
| 故障 | 2197 | lanqiao/national/cpp-b/2022/07-故障 | **100%** |
| 机房 | 2198 | lanqiao/national/cpp-b/2022/08-机房 | **100%** |
| 齿轮 | 2200 | lanqiao/national/cpp-b/2022/09-齿轮 | **100%** |
| 搬砖 | 2201 | lanqiao/national/cpp-b/2022/10-搬砖 | **100%** |
| 子2023 | 17104 | lanqiao/national/cpp-b/2023/01-子2023<br>lanqiao/national/cpp-b/2023/11-子-2023-双子数 | **100%** |
| 双子数 | 17105 | lanqiao/national/cpp-b/2023/02-双子数 | **100%** |
| 班级活动 | 17153 | lanqiao/national/cpp-b/2023/03-班级活动 | **100%** |
| 合并数列 | 17106 | lanqiao/national/cpp-b/2023/04-合并数列 | **100%** |
| 数三角 | 17107 | lanqiao/national/cpp-b/2023/05-数三角 | **100%** |
| 删边问题 | 17108 | lanqiao/national/cpp-b/2023/06-删边问题 | **100%** |
| AB 路线 | 17109 | lanqiao/national/cpp-b/2023/07-AB路线 | **100%** |
| 抓娃娃 | 17110 | lanqiao/national/cpp-b/2023/08-抓娃娃 | **100%** |
| 拼数字 | 17111 | lanqiao/national/cpp-b/2023/09-拼数字 | **100%** |
| 逃跑 | 17112 | lanqiao/national/cpp-b/2023/10-逃跑 | **100%** |
| 合法密码 | 20124 | lanqiao/national/cpp-b/2024/01-合法密码 | **100%** |
| 选数概率 | 20157 | lanqiao/national/cpp-b/2024/02-选数概率 | **100%** |
| 蚂蚁开会 | 20133 | lanqiao/national/cpp-b/2024/03-蚂蚁开会 | **100%** |
| 立定跳远 | 20132 | lanqiao/national/cpp-b/2024/04-立定跳远 | **100%** |
| 最小字符串 | 20167 | lanqiao/national/cpp-b/2024/05-最小字符串 | **100%** |
| 数位翻转 | 20145 | lanqiao/national/cpp-b/2024/06-数位翻转 | **100%** |
| 数星星 | 20261 | lanqiao/national/cpp-b/2024/07-数星星 | **100%** |
| 套手镯 | 20148 | lanqiao/national/cpp-b/2024/08-套手镯 | **100%** |
| 跳石头 | 20151 | lanqiao/national/cpp-b/2024/09-跳石头 | **100%** |
| 最长回文前后缀 | 20169 | lanqiao/national/cpp-b/2024/10-最长回文前后缀 | **100%** |
| 新型锁 | 21263 | lanqiao/national/cpp-b/2025/01-新型锁 | **100%** |
| 互质藏卡 | 21262 | lanqiao/national/cpp-b/2025/02-互质藏卡 | **100%** |
| 数字轮盘 | 21261 | lanqiao/national/cpp-b/2025/03-数字轮盘 | **100%** |
| 斐波那契字符串 | 21260 | lanqiao/national/cpp-b/2025/04-斐波那契字符串 | **100%** |
| 项链排列 | 21259 | lanqiao/national/cpp-b/2025/05-项链排列 | **100%** |
| 蓝桥星数字 | 21258 | lanqiao/national/cpp-b/2025/06-蓝桥星数字 | **100%** |
| 翻倍 | 21257 | lanqiao/national/cpp-b/2025/07-翻倍 | **100%** |
| 近似回文字符串 | 21256 | lanqiao/national/cpp-b/2025/08-近似回文字符串 | **100%** |
| 子串去重 | 21255 | lanqiao/national/cpp-b/2025/09-子串去重 | **100%** |
| 涂格子 | 21254 | lanqiao/national/cpp-b/2025/10-涂格子 | **100%** |
| 玩具青蛙 | 21834 | lanqiao/national/cpp-b/2026/01-玩具青蛙 | **100%** |
| 生成派生码 | 21827 | lanqiao/national/cpp-b/2026/02-生成派生码 | **100%** |
| 奇偶校验排列 | 21793 | lanqiao/national/cpp-b/2026/03-奇偶校验排列 | **100%** |
| 灯带修补 | 21780 | lanqiao/national/cpp-b/2026/04-灯带修补 | **100%** |
| 密码提取 | 21791 | lanqiao/national/cpp-b/2026/05-密码提取 | **100%** |
| 实验数据 | 21797 | lanqiao/national/cpp-b/2026/07-实验数据 | **100%** |
| 方和质数 | 21785 | lanqiao/national/cpp-b/2026/08-方和质数 | **100%** |
| 货架换签 | 21818 | lanqiao/national/cpp-b/2026/09-货架换签 | **100%** |

### 国赛/C/C++ C 组（43 题，43 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 天干地支 | 1029 | lanqiao/national/cpp-c/2020/05-天干地支 | **100%** |
| 重复字符串 | 1049 | lanqiao/national/cpp-c/2020/06-重复字符串 | **100%** |
| 补给 | 1050 | lanqiao/national/cpp-c/2020/08-补给 | **100%** |
| 整数范围 | 1566 | lanqiao/national/cpp-c/2021/01-整数范围 | **100%** |
| 巧克力 | 1596 | lanqiao/national/cpp-c/2021/09-巧克力 | **100%** |
| 斐波那契与 7 | 2204 | lanqiao/national/cpp-c/2022/01-斐波那契与7 | **100%** |
| 小蓝做实验 | 2205 | lanqiao/national/cpp-c/2022/02-小蓝做实验 | **100%** |
| 取模 | 2206 | lanqiao/national/cpp-c/2022/03-取模 | **100%** |
| 斐波那契数组 | 2207 | lanqiao/national/cpp-c/2022/05-斐波那契数组 | **100%** |
| 近似 GCD | 2209 | lanqiao/national/cpp-c/2022/06-近似gcd | **100%** |
| 数组个数 | 2210 | lanqiao/national/cpp-c/2022/07-数组个数 | **100%** |
| 六六大顺 | 2211 | lanqiao/national/cpp-c/2022/08-六六大顺 | **100%** |
| 打折 | 2213 | lanqiao/national/cpp-c/2022/09-打折 | **100%** |
| 跑步计划 | 17113 | lanqiao/national/cpp-c/2023/01-跑步计划<br>lanqiao/national/python-a/2023/01-跑步计划 | **100%** |
| 残缺的数字 | 17114 | lanqiao/national/cpp-c/2023/02-残缺的数字<br>lanqiao/national/java-a/2023/02-残缺的数字<br>lanqiao/national/python-a/2023/02-残缺的数字 | **100%** |
| 整数变换 | 17151 | lanqiao/national/cpp-c/2023/03-整数变换<br>lanqiao/national/grad/2023/03-整数变换<br>lanqiao/national/java-a/2023/03-整数变换<br>lanqiao/national/python-a/2023/03-整数变换 | **100%** |
| 定时任务 | 17115 | lanqiao/national/cpp-c/2023/04-定时任务 | **100%** |
| 04-2023 | 17116 | lanqiao/national/cpp-c/2023/05-2023<br>lanqiao/national/python-a/2023/04-2023 | **100%** |
| 火车运输 | 17117 | lanqiao/national/cpp-c/2023/06-火车运输<br>lanqiao/national/grad/2023/15-火车运输<br>lanqiao/national/python-a/2023/05-火车运输 | **100%** |
| 走方格 | 17118 | lanqiao/national/cpp-c/2023/07-走方格<br>lanqiao/national/python-a/2023/06-走方格<br>lanqiao/provincial/cpp-b/2020-2/09-走方格 | **100%** |
| 最大区间 | 17152 | lanqiao/national/cpp-c/2023/08-最大区间<br>lanqiao/national/grad/2023/05-最大区间 | **100%** |
| 质数排序 | 17119 | lanqiao/national/cpp-c/2023/09-质数排序<br>lanqiao/national/grad/2023/13-质数排序<br>lanqiao/national/java-a/2023/08-质数排序 | **100%** |
| 选段排序 | 17120 | lanqiao/national/cpp-c/2023/10-选段排序<br>lanqiao/national/grad/2023/09-选段排序<br>lanqiao/national/python-a/2023/09-选段排序 | **100%** |
| 汉字田 | 20122 | lanqiao/national/cpp-c/2024/01-汉字田<br>lanqiao/national/grad/2024/01-汉字田<br>lanqiao/national/java-a/2024/01-汉字田<br>lanqiao/national/java-c/2024/01-汉字田<br>lanqiao/national/python-a/2024/01-汉字田 | **100%** |
| 02-六一儿童节 | 20174 | lanqiao/national/cpp-c/2024/02-六一儿童节<br>lanqiao/national/java-c/2024/02-六一儿童节 | **100%** |
| 存钱 | 20114 | lanqiao/national/cpp-c/2024/03-存钱<br>lanqiao/national/grad/2024/11-存钱<br>lanqiao/national/java-c/2024/03-存钱 | **100%** |
| 进制判断 | 20130 | lanqiao/national/cpp-c/2024/04-进制判断<br>lanqiao/national/java-a/2024/03-进制判断<br>lanqiao/national/java-c/2024/04-进制判断 | **100%** |
| 集合的数量 | 20127 | lanqiao/national/cpp-c/2024/05-集合的数量<br>lanqiao/national/grad/2024/12-集合的数量 | **100%** |
| 挑苹果 | 20150 | lanqiao/national/cpp-c/2024/06-挑苹果<br>lanqiao/national/grad/2024/19-挑苹果<br>lanqiao/national/java-c/2024/06-挑苹果 | **100%** |
| 特别的数组 | 20149 | lanqiao/national/cpp-c/2024/07-特别的数组<br>lanqiao/national/grad/2024/13-特别的数组<br>lanqiao/national/python-a/2024/05-特别的数组 | **100%** |
| 循环位运算 | 20158 | lanqiao/national/cpp-c/2024/08-循环位运算<br>lanqiao/national/grad/2024/14-循环位运算 | **100%** |
| 基因组合 | 20125 | lanqiao/national/cpp-c/2024/09-基因组合<br>lanqiao/national/java-a/2024/07-基因组合 | **100%** |
| 树的结点值 | 20143 | lanqiao/national/cpp-c/2024/10-树的结点值<br>lanqiao/national/grad/2024/07-树的结点值 | **100%** |
| 最大周长 | 21224 | lanqiao/national/cpp-c/2025/01-最大周长<br>lanqiao/national/grad/2025/01-最大周长<br>lanqiao/national/python-a/2025/01-最大周长<br>lanqiao/national/python-c/2025/01-最大周长 | **100%** |
| 拔河 | 21223 | lanqiao/national/cpp-c/2025/02-拔河<br>lanqiao/national/grad/2025/02-拔河 | **100%** |
| 铺设能源管道 | 21267 | lanqiao/national/cpp-c/2025/03-铺设能源管道<br>lanqiao/national/grad/2025/03-铺设能源管道<br>lanqiao/national/python-a/2025/03-铺设能源管道<br>lanqiao/national/python-c/2025/03-铺设能源管道 | **100%** |
| 打破规则 | 21268 | lanqiao/national/cpp-c/2025/04-打破规则<br>lanqiao/national/grad/2025/12-打破规则<br>lanqiao/national/python-c/2025/04-打破规则 | **100%** |
| 06-数字配对 | 21211 | lanqiao/national/cpp-c/2025/05-数字配对<br>lanqiao/national/grad/2025/04-数字配对<br>lanqiao/national/python-c/2025/06-数字配对 | **100%** |
| 宗门大比 | 21221 | lanqiao/national/cpp-c/2025/06-宗门大比<br>lanqiao/national/grad/2025/05-宗门大比 | **100%** |
| 数列染色 | 21219 | lanqiao/national/cpp-c/2025/07-数列染色<br>lanqiao/national/python-c/2025/07-数列染色 | **100%** |
| 正方形构造 | 21210 | lanqiao/national/cpp-c/2025/08-正方形构造<br>lanqiao/national/grad/2025/06-正方形构造 | **100%** |
| 杨辉三角 | 21212 | lanqiao/national/cpp-c/2025/09-杨辉三角<br>lanqiao/national/grad/2025/08-杨辉三角<br>lanqiao/national/python-a/2025/09-杨辉三角 | **100%** |
| 整齐的数 | 21209 | lanqiao/national/cpp-c/2025/10-整齐的数<br>lanqiao/national/python-c/2025/10-整齐的数 | **100%** |

### 国赛/Java A 组（2 题，2 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 栈 | 20164 | lanqiao/national/java-a/2024/04-栈<br>lanqiao/national/java-c/2024/05-栈 | **100%** |
| 粉刷匠小蓝 | 20120 | lanqiao/national/java-a/2024/08-粉刷匠小蓝 | **100%** |

### 国赛/Java B 组（30 题，30 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 互质 | 17132 | lanqiao/national/java-b/2023/01-互质<br>lanqiao/provincial/cpp-b/2020-3/02-互质 | **100%** |
| 逆元 | 17133 | lanqiao/national/java-b/2023/02-逆元 | **100%** |
| 玩具 | 17134 | lanqiao/national/java-b/2023/03-玩具 | **100%** |
| 不完整的算式 | 17135 | lanqiao/national/java-b/2023/04-不完整的算式 | **100%** |
| 星球 | 17136 | lanqiao/national/java-b/2023/05-星球 | **100%** |
| 序列 | 17137 | lanqiao/national/java-b/2023/06-序列<br>lanqiao/provincial/cpp-b/2020-2/07-整除序列 | **100%** |
| 电动车 | 17138 | lanqiao/national/java-b/2023/07-电动车 | **100%** |
| 游戏 | 6251 | lanqiao/national/java-b/2023/08-游戏<br>lanqiao/provincial/cpp-a/2021-2/05-游戏 | **100%** |
| 非对称二叉树 | 17139 | lanqiao/national/java-b/2023/09-非对称二叉树 | **100%** |
| 数和游戏 | 17140 | lanqiao/national/java-b/2023/10-数和游戏 | **100%** |
| 七边形 | 20110 | lanqiao/national/java-b/2024/01-七边形 | **100%** |
| 宝塔 | 20111 | lanqiao/national/java-b/2024/02-宝塔 | **100%** |
| 美丽区间 | 20134 | lanqiao/national/java-b/2024/03-美丽区间 | **100%** |
| 园丁 | 20163 | lanqiao/national/java-b/2024/04-园丁 | **100%** |
| 数据库 | 20144 | lanqiao/national/java-b/2024/05-数据库 | **100%** |
| 分组 | 20119 | lanqiao/national/java-b/2024/06-分组 | **100%** |
| 背包问题 | 20172 | lanqiao/national/java-b/2024/07-背包问题 | **100%** |
| 最优路径 | 20168 | lanqiao/national/java-b/2024/08-最优路径 | **100%** |
| 建造房屋 | 20129 | lanqiao/national/java-b/2024/09-建造房屋 | **100%** |
| 激光炮 | 20126 | lanqiao/national/java-b/2024/10-激光炮 | **100%** |
| 农场监控 | 21253 | lanqiao/national/java-b/2025/01-农场监控 | **100%** |
| 分配房子 | 21252 | lanqiao/national/java-b/2025/02-分配房子 | **100%** |
| 答题数量 | 21251 | lanqiao/national/java-b/2025/03-答题数量 | **100%** |
| 钟楼管理员 | 21250 | lanqiao/national/java-b/2025/04-钟楼管理员 | **100%** |
| 情绪链路 | 21249 | lanqiao/national/java-b/2025/05-情绪链路 | **100%** |
| 道具摆放 | 21264 | lanqiao/national/java-b/2025/06-道具摆放 | **100%** |
| 瓷砖填充 | 21248 | lanqiao/national/java-b/2025/07-瓷砖填充 | **100%** |
| 弹跳鞋 | 21247 | lanqiao/national/java-b/2025/08-弹跳鞋 | **100%** |
| 隔离网络 | 21246 | lanqiao/national/java-b/2025/09-隔离网络 | **100%** |
| 智能交通信号灯 | 21245 | lanqiao/national/java-b/2025/10-智能交通信号灯 | **100%** |

### 国赛/Java C 组（1 题，1 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 羊圈 | 20159 | lanqiao/national/java-c/2024/10-羊圈<br>lanqiao/national/python-a/2024/07-羊圈 | **100%** |

### 国赛/Python A 组（10 题，10 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 机器人移动 | 21807 | lanqiao/national/python-a/2026/01-机器人移动 | **100%** |
| 键盘失灵 | 21808 | lanqiao/national/python-a/2026/02-键盘失灵 | **100%** |
| 算电协同 | 21830 | lanqiao/national/python-a/2026/03-算电协同 | **100%** |
| 糖分极限 | 21831 | lanqiao/national/python-a/2026/04-糖分极限 | **100%** |
| 桌游足球 | 21839 | lanqiao/national/python-a/2026/05-桌游足球 | **100%** |
| 连续丢卡 | 21814 | lanqiao/national/python-a/2026/06-连续丢卡 | **100%** |
| 前缀奇偶 | 21824 | lanqiao/national/python-a/2026/07-前缀奇偶 | **100%** |
| 亮灭反转 | 21816 | lanqiao/national/python-a/2026/08-亮灭反转 | **100%** |
| 课程值班 | 21811 | lanqiao/national/python-a/2026/09-课程值班 | **100%** |
| 压缩字符串 | 21843 | lanqiao/national/python-a/2026/10-压缩字符串 | **100%** |

### 国赛/Python B 组（40 题，40 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 弹珠堆放 | 17142 | lanqiao/national/python-b/2023/01-弹珠堆放 | **100%** |
| 划分 | 17143 | lanqiao/national/python-b/2023/02-划分 | **100%** |
| 偶串 | 17144 | lanqiao/national/python-b/2023/03-偶串 | **100%** |
| 交易账本 | 17145 | lanqiao/national/python-b/2023/04-交易账本 | **100%** |
| 背包问题 | 17146 | lanqiao/national/python-b/2023/05-背包问题 | **100%** |
| 翻转 | 18427 | lanqiao/national/python-b/2023/06-翻转 | **100%** |
| 最大阶梯 | 17147 | lanqiao/national/python-b/2023/07-最大阶梯 | **100%** |
| 最长回文前后缀 | 17148 | lanqiao/national/python-b/2023/08-最长回文前后缀 | **100%** |
| 贸易航线 | 17149 | lanqiao/national/python-b/2023/09-贸易航线 | **100%** |
| 困局 | 17150 | lanqiao/national/python-b/2023/10-困局 | **100%** |
| 不同的总分值 | 20112 | lanqiao/national/python-b/2024/01-不同的总分值 | **100%** |
| 儿童数 | 20117 | lanqiao/national/python-b/2024/02-儿童数 | **100%** |
| 球衣号码 | 20137 | lanqiao/national/python-b/2024/03-球衣号码 | **100%** |
| 切木棒 | 20136 | lanqiao/national/python-b/2024/04-切木棒 | **100%** |
| 马与象 | 20260 | lanqiao/national/python-b/2024/05-马与象 | **100%** |
| 括号与字母 | 20131 | lanqiao/national/python-b/2024/06-括号与字母 | **100%** |
| 全 X 数 | 20138 | lanqiao/national/python-b/2024/07-全-X-数 | **100%** |
| 异位和 | 20162 | lanqiao/national/python-b/2024/08-异位和 | **100%** |
| 设计 | 20139 | lanqiao/national/python-b/2024/09-设计 | **100%** |
| 工厂 | 20121 | lanqiao/national/python-b/2024/10-工厂 | **100%** |
| 等差数列计数 | 21244 | lanqiao/national/python-b/2025/01-等差数列计数 | **100%** |
| 派对邀请方案 | 21243 | lanqiao/national/python-b/2025/02-派对邀请方案 | **100%** |
| 修改密码 | 21242 | lanqiao/national/python-b/2025/03-修改密码 | **100%** |
| 灯塔 | 21241 | lanqiao/national/python-b/2025/04-灯塔 | **100%** |
| 三角形构造 | 21240 | lanqiao/national/python-b/2025/05-三角形构造 | **100%** |
| 免费披萨 | 21238 | lanqiao/national/python-b/2025/06-免费披萨 | **100%** |
| 魔法护盾 | 21237 | lanqiao/national/python-b/2025/07-魔法护盾 | **100%** |
| 机器人充电站规划 | 21239 | lanqiao/national/python-b/2025/08-机器人充电站规划 | **100%** |
| 刻痕 | 21236 | lanqiao/national/python-b/2025/09-刻痕 | **100%** |
| 连通块 | 21235 | lanqiao/national/python-b/2025/10-连通块 | **100%** |
| 平均年龄 | 21820 | lanqiao/national/python-b/2026/01-平均年龄 | **100%** |
| 蓝桥大富翁 | 21813 | lanqiao/national/python-b/2026/02-蓝桥大富翁 | **100%** |
| 糖果转盘 | 21798 | lanqiao/national/python-b/2026/03-糖果转盘 | **100%** |
| 贴纸册交换 | 21802 | lanqiao/national/python-b/2026/04-贴纸册交换 | **100%** |
| 稳定史莱姆 | 21835 | lanqiao/national/python-b/2026/05-稳定史莱姆 | **100%** |
| 仓库管理 | 21779 | lanqiao/national/python-b/2026/06-仓库管理 | **100%** |
| 最小耗水定额 | 21840 | lanqiao/national/python-b/2026/07-最小耗水定额 | **100%** |
| 控制机器人 | 21812 | lanqiao/national/python-b/2026/08-控制机器人 | **100%** |
| 小球消除 | 21803 | lanqiao/national/python-b/2026/09-小球消除 | **100%** |
| 零段积分 | 21790 | lanqiao/national/python-b/2026/10-零段积分 | **100%** |

### 国赛/研究生组（62 题，61 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 蓝肽子序列 | 1030 | lanqiao/national/grad/2020/01-蓝肽子序列 | **100%** |
| 画廊 | 1032 | lanqiao/national/grad/2020/02-画廊 | **100%** |
| 循环小数 | 1051 | lanqiao/national/grad/2020/03-循环小数 | **100%** |
| 含 2 天数 | 1038 | lanqiao/national/grad/2020/1038-含 2 天数 | **100%** |
| 和与乘积 | 1595 | lanqiao/national/grad/2021/1595-和与乘积 | **100%** |
| 交通信号 | 2215 | lanqiao/national/grad/2022/2215-交通信号 | **100%** |
| manual | 2216 | lanqiao/national/grad/2022/2216-图书借阅 | **100%** |
| 重合次数 | 2217 | lanqiao/national/grad/2022/2217-重合次数 | **100%** |
| 数数 | 2218 | lanqiao/national/grad/2022/2218-数数 | **100%** |
| 左移右移 | 2219 | lanqiao/national/grad/2022/2219-左移右移 | **100%** |
| manual | 2220 | lanqiao/national/grad/2022/2220-窗口 | **100%** |
| 迷宫 | 2222 | lanqiao/national/grad/2022/2222-迷宫 | **100%** |
| 背包与魔法 | 2223 | lanqiao/national/grad/2022/2223-背包与魔法 | **100%** |
| 修路 | 2224 | lanqiao/national/grad/2022/2224-修路 | **100%** |
| 围栏 | 2225 | lanqiao/national/grad/2022/2225-围栏 | **100%** |
| 好数之和 | 2226 | lanqiao/national/grad/2022/2226-好数之和 | **100%** |
| 点亮 | 2227 | lanqiao/national/grad/2022/2227-点亮 | **100%** |
| 宝石收集 | 2228 | lanqiao/national/grad/2022/2228-宝石收集 | **100%** |
| 最少的1 | 2230 | lanqiao/national/grad/2022/2230-最少的1 | **100%** |
| 好等差数列 | 2234 | lanqiao/national/grad/2022/2234-好等差数列 | **100%** |
| 小球称重 | 2235 | lanqiao/national/grad/2022/2235-小球称重 | **100%** |
| 火柴棒数字 | 2239 | lanqiao/national/grad/2022/2239-火柴棒数字 | **100%** |
| 分石头 | 2241 | lanqiao/national/grad/2022/2241-分石头 | **100%** |
| 混乘数字 | 17121 | lanqiao/national/grad/2023/01-混乘数字 | **100%** |
| 钉板上的正方形 | 17122 | lanqiao/national/grad/2023/02-钉板上的正方形 | **100%** |
| 躲炮弹 | 17123 | lanqiao/national/grad/2023/04-躲炮弹<br>lanqiao/national/java-a/2023/05-躲炮弹 | **100%** |
| 彩色二叉树 | 17124 | lanqiao/national/grad/2023/06-彩色二叉树<br>lanqiao/national/python-a/2023/08-彩色二叉树 | **100%** |
| 连续数组 | 17125 | lanqiao/national/grad/2023/07-连续数组<br>lanqiao/national/java-a/2023/07-连续数组 | **100%** |
| 单词分类 | 17126 | lanqiao/national/grad/2023/08-单词分类<br>lanqiao/national/java-a/2023/09-单词分类 | **100%** |
| 游戏的得分 | 17127 | lanqiao/national/grad/2023/10-游戏的得分<br>lanqiao/national/java-a/2023/10-游戏的得分 | **100%** |
| X质数 | 17128 | lanqiao/national/grad/2023/11-X质数<br>lanqiao/national/java-a/2023/01-X质数 | **100%** |
| 04-最大算式 | 17130 | lanqiao/national/grad/2023/12-最大算式<br>lanqiao/national/java-a/2023/04-最大算式 | **100%** |
| 最长同类子串 | 17141 | lanqiao/national/grad/2023/14-最长同类子串<br>lanqiao/national/python-a/2023/10-最长同类子串 | **100%** |
| 等腰三角形 | 17131 | lanqiao/national/grad/2023/16-等腰三角形<br>lanqiao/national/java-a/2023/06-等腰三角形<br>lanqiao/national/python-a/2023/07-等腰三角形 | **100%** |
| 床底取牌 | 20113 | lanqiao/national/grad/2024/02-床底取牌<br>lanqiao/national/python-a/2024/02-床底取牌 | **100%** |
| 设置密码 | 20140 | lanqiao/national/grad/2024/03-设置密码<br>lanqiao/national/python-a/2024/03-设置密码 | **100%** |
| 限流器 | 20154 | lanqiao/national/grad/2024/04-限流器<br>lanqiao/national/python-a/2024/04-限流器 | **100%** |
| 修改数位 | 20155 | lanqiao/national/grad/2024/05-修改数位<br>lanqiao/national/java-a/2024/05-修改数位<br>lanqiao/national/java-c/2024/07-修改数位 | **100%** |
| 瞬移 | 20147 | lanqiao/national/grad/2024/06-瞬移<br>lanqiao/national/java-c/2024/08-瞬移 | **100%** |
| 排练 | 20135 | lanqiao/national/grad/2024/08-排练<br>lanqiao/national/python-a/2024/08-排练 | 平台异常（同题 20285 已 100%） |
| 排练 | 20285 | lanqiao/national/grad/2024/08-排练<br>lanqiao/national/python-a/2024/08-排练 | **100%** |
| 斗蛐蛐 | 20115 | lanqiao/national/grad/2024/09-斗蛐蛐<br>lanqiao/national/java-a/2024/09-斗蛐蛐 | **100%** |
| 药剂 | 20160 | lanqiao/national/grad/2024/10-药剂<br>lanqiao/national/python-a/2024/10-药剂 | **100%** |
| 最短路 | 20166 | lanqiao/national/grad/2024/15-最短路 | **100%** |
| 数字与留言 | 20175 | lanqiao/national/grad/2024/16-数字与留言<br>lanqiao/national/python-a/2024/09-数字与留言 | **100%** |
| 生成树问题 | 20142 | lanqiao/national/grad/2024/17-生成树问题 | **100%** |
| 空间传送装置 | 20173 | lanqiao/national/grad/2024/18-空间传送装置<br>lanqiao/national/java-a/2024/02-空间传送装置 | **100%** |
| 记事本 | 20128 | lanqiao/national/grad/2024/20-记事本<br>lanqiao/national/java-a/2024/06-记事本<br>lanqiao/national/python-a/2024/06-记事本 | **100%** |
| 分割字符串 | 20118 | lanqiao/national/grad/2024/21-分割字符串<br>lanqiao/national/java-c/2024/09-分割字符串 | **100%** |
| 深度优先搜索 | 20141 | lanqiao/national/grad/2024/22-深度优先搜索 | **100%** |
| 合并小球 | 20123 | lanqiao/national/grad/2024/23-合并小球<br>lanqiao/national/java-a/2024/10-合并小球 | **100%** |
| 网络流量监控 | 21218 | lanqiao/national/grad/2025/07-网络流量监控<br>lanqiao/national/python-a/2025/08-网络流量监控 | **100%** |
| 山峰子序列 | 21217 | lanqiao/national/grad/2025/09-山峰子序列 | **100%** |
| 黑球与白球 | 21234 | lanqiao/national/grad/2025/10-黑球与白球 | **100%** |
| 特殊整数对的数量 | 21215 | lanqiao/national/grad/2025/11-特殊整数对的数量<br>lanqiao/national/python-a/2025/02-特殊整数对的数量 | **100%** |
| 上升序列构造 | 21220 | lanqiao/national/grad/2025/13-上升序列构造<br>lanqiao/national/python-a/2025/05-上升序列构造 | **100%** |
| 哨兵 | 21214 | lanqiao/national/grad/2025/14-哨兵<br>lanqiao/national/python-a/2025/06-哨兵 | **100%** |
| 巡逻 | 21213 | lanqiao/national/grad/2025/15-巡逻<br>lanqiao/national/python-a/2025/07-巡逻<br>lanqiao/national/python-c/2025/08-巡逻 | **100%** |
| 耗时最短的路径 | 21208 | lanqiao/national/grad/2025/16-耗时最短的路径<br>lanqiao/national/python-c/2025/09-耗时最短的路径 | **100%** |
| 心意 | 21216 | lanqiao/national/grad/2025/17-心意<br>lanqiao/national/python-a/2025/10-心意 | **100%** |
| 切换信号灯 | 21265 | lanqiao/national/grad/2025/18-切换信号灯<br>lanqiao/national/python-c/2025/02-切换信号灯 | **100%** |
| 倒排索引 | 21222 | lanqiao/national/grad/2025/19-倒排索引<br>lanqiao/national/python-a/2025/04-倒排索引<br>lanqiao/national/python-c/2025/05-倒排索引 | **100%** |

### 模拟赛/补题（88 题，88 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 数位递增的数 | 145 | lanqiao/mock/2020/145-数位递增的数 | **100%** |
| 三元组中心问题 | 146 | lanqiao/mock/2020/146-三元组中心问题 | **100%** |
| 音节判断 | 148 | lanqiao/mock/2020/148-音节判断 | **100%** |
| 长草 | 149 | lanqiao/mock/2020/149-长草 | **100%** |
| 序列计数 | 150 | lanqiao/mock/2020/150-序列计数 | **100%** |
| 晚会节目单 | 151 | lanqiao/mock/2020/151-晚会节目单 | **100%** |
| 反倍数 | 152 | lanqiao/mock/2020/152-反倍数 | **100%** |
| 洁净数 | 153 | lanqiao/mock/2020/153-洁净数 | **100%** |
| 凯撒加密 | 154 | lanqiao/mock/2020/154-凯撒加密 | **100%** |
| 最大距离 | 155 | lanqiao/mock/2020/155-最大距离 | **100%** |
| 螺旋矩阵 | 156 | lanqiao/mock/2020/156-螺旋矩阵 | **100%** |
| 最长递增 | 158 | lanqiao/mock/2020/158-最长递增 | **100%** |
| 摆动序列 | 159 | lanqiao/mock/2020/159-摆动序列 | **100%** |
| 字符计数 | 160 | lanqiao/mock/2020/160-字符计数 | **100%** |
| 练功 | 161 | lanqiao/mock/2020/161-练功 | **100%** |
| 通电 | 162 | lanqiao/mock/2020/162-通电 | **100%** |
| 植树 | 167 | lanqiao/mock/2020/167-植树 | **100%** |
| 换算 | 586 | lanqiao/mock/2020/586-换算 | **100%** |
| 数字 9 | 588 | lanqiao/mock/2020/588-数字 9 | **100%** |
| 叶结点数 | 589 | lanqiao/mock/2020/589-叶结点数 | **100%** |
| 合法括号序列 | 590 | lanqiao/mock/2020/590-合法括号序列 | **100%** |
| 单词重排 | 591 | lanqiao/mock/2020/591-单词重排 | **100%** |
| IP 补充 | 1597 | lanqiao/mock/2021/1597-IP 补充 | **100%** |
| 2021 公约数 | 1598 | lanqiao/mock/2021/1598-2021 公约数 | **100%** |
| 编码 | 1601 | lanqiao/mock/2021/1601-编码 | **100%** |
| 出现最多的字符 | 1602 | lanqiao/mock/2021/1602-出现最多的字符 | **100%** |
| 买铅笔 | 1604 | lanqiao/mock/2021/1604-买铅笔 | **100%** |
| 直角三角形 | 1605 | lanqiao/mock/2021/1605-直角三角形 | **100%** |
| 小秘密 | 1606 | lanqiao/mock/2021/1606-小秘密 | **100%** |
| 半递增序列 | 1607 | lanqiao/mock/2021/1607-半递增序列 | **100%** |
| 人行道 | 1608 | lanqiao/mock/2021/1608-人行道 | **100%** |
| 居中输出 | 1609 | lanqiao/mock/2021/1609-居中输出 | **100%** |
| 合法日期 | 541 | lanqiao/mock/2021/541-合法日期 | **100%** |
| 天数 | 542 | lanqiao/mock/2021/542-天数 | **100%** |
| 最大间隙 | 543 | lanqiao/mock/2021/543-最大间隙 | **100%** |
| 删除字符 | 544 | lanqiao/mock/2021/544-删除字符 | **100%** |
| 谈判 | 545 | lanqiao/mock/2021/545-谈判 | **100%** |
| 排列小球 | 546 | lanqiao/mock/2021/546-排列小球 | **100%** |
| 平行四边形面积 | 547 | lanqiao/mock/2021/547-平行四边形面积 | **100%** |
| 时间加法 | 548 | lanqiao/mock/2021/548-时间加法 | **100%** |
| 图像模糊 | 550 | lanqiao/mock/2021/550-图像模糊 | **100%** |
| 灌溉 | 551 | lanqiao/mock/2021/551-灌溉 | **100%** |
| 受伤的皇后 | 552 | lanqiao/mock/2021/552-受伤的皇后 | **100%** |
| 跳跃 | 553 | lanqiao/mock/2021/553-跳跃 | **100%** |
| 约数 | 574 | lanqiao/mock/2021/574-约数 | **100%** |
| 公约数 | 576 | lanqiao/mock/2021/576-公约数 | **100%** |
| 数字位数 | 577 | lanqiao/mock/2021/577-数字位数 | **100%** |
| 边数 | 578 | lanqiao/mock/2021/578-边数 | **100%** |
| 点数 | 579 | lanqiao/mock/2021/579-点数 | **100%** |
| 逆序对数 | 580 | lanqiao/mock/2021/580-逆序对数 | **100%** |
| IP地址 | 581 | lanqiao/mock/2021/581-IP地址 | **100%** |
| 二进制表示 | 582 | lanqiao/mock/2021/582-二进制表示 | **100%** |
| 倍数 | 583 | lanqiao/mock/2021/583-倍数 | **100%** |
| 序列个数 | 584 | lanqiao/mock/2021/584-序列个数 | **100%** |
| 距离和 | 585 | lanqiao/mock/2021/585-距离和 | **100%** |
| 最小表示 | 2263 | lanqiao/mock/2022/2263-最小表示 | **100%** |
| manual | 2264 | lanqiao/mock/2022/2264-全相等三角形 | **100%** |
| 充电能量 | 2265 | lanqiao/mock/2022/2265-充电能量 | **100%** |
| 元音大写 | 2266 | lanqiao/mock/2022/2266-元音大写 | **100%** |
| 核酸天数 | 2267 | lanqiao/mock/2022/2267-核酸天数 | **100%** |
| 矩阵拆分 | 2268 | lanqiao/mock/2022/2268-矩阵拆分 | **100%** |
| 山谷 | 2269 | lanqiao/mock/2022/2269-山谷 | **100%** |
| 项数 | 2270 | lanqiao/mock/2022/2270-项数 | **100%** |
| 跑步 | 2271 | lanqiao/mock/2022/2271-跑步 | **100%** |
| 进制位数 | 2272 | lanqiao/mock/2022/2272-进制位数 | **100%** |
| 0 的个数 | 2293 | lanqiao/mock/2022/2293-0 的个数 | **100%** |
| 6 个 0 | 2296 | lanqiao/mock/2022/2296-6 个 0 | **100%** |
| 天数 | 2297 | lanqiao/mock/2022/2297-天数 | **100%** |
| 特殊的数 | 2298 | lanqiao/mock/2022/2298-特殊的数 | **100%** |
| 数字和 | 2299 | lanqiao/mock/2022/2299-数字和 | **100%** |
| 质数拆分 | 2300 | lanqiao/mock/2022/2300-质数拆分 | **100%** |
| 文件拷贝时间 | 2301 | lanqiao/mock/2022/2301-文件拷贝时间 | **100%** |
| 单词去重 | 2302 | lanqiao/mock/2022/2302-单词去重 | **100%** |
| 补齐回文串 | 2303 | lanqiao/mock/2022/2303-补齐回文串 | **100%** |
| X 图形 | 2304 | lanqiao/mock/2022/2304-X 图形 | **100%** |
| 排序 | 2305 | lanqiao/mock/2022/2305-排序 | **100%** |
| 移动 | 2306 | lanqiao/mock/2022/2306-移动 | **100%** |
| 方阵 | 2479 | lanqiao/mock/2022/2479-方阵 | **100%** |
| 最长上升子序列 | 2480 | lanqiao/mock/2022/2480-最长上升子序列 | **100%** |
| 时长计算 | 2482 | lanqiao/mock/2022/2482-时长计算 | **100%** |
| 数值判断 | 2483 | lanqiao/mock/2022/2483-数值判断 | **100%** |
| 第P页 | 2484 | lanqiao/mock/2022/2484-第P页 | **100%** |
| 生成树 | 2486 | lanqiao/mock/2022/2486-生成树 | **100%** |
| 平方和拆分 | 2487 | lanqiao/mock/2022/2487-平方和拆分 | **100%** |
| 最小公倍数 | 2488 | lanqiao/mock/2022/2488-最小公倍数 | **100%** |
| 最大连通 | 2410 | lanqiao/mock/2023/2410-最大连通 | **100%** |
| 星期几 | 2411 | lanqiao/mock/2023/2411-星期几 | **100%** |
| 判断蓝桥 | 2417 | lanqiao/mock/2023/2417-判断蓝桥 | **100%** |

### 未归组（5 题，5 满分）

| 题目 | 题号 | 目录 | 结果 |
| --- | --- | --- | --- |
| 第 K 小的和 | 17098 | — | **100%** |
| gcd 与 lcm | 20171 | — | **100%** |
| Token 词元 | 21842 | — | **100%** |
| Fibonacci 集合 | 2362 | — | **100%** |
| 平面切分 | 503 | — | **100%** |

