# 蓝桥 OJ 实测索引

本仓库的蓝桥题解不只「本地过样例」：逐题把实现提交到蓝桥云课判题，按平台返回的测试点通过率记结果，
过了写 100%，没过写分数和卡点。这份索引是全部实测记录，不是抽样。

## 汇总

- 实测 **542** 题，落在 **621** 个题目目录（同一道题在不同组别各存一份，只按题提交一次；79 个是副本目录）
- **541** 题 **100%** 通过：早前批次 **397** 题 + 分批补做 **19** 题 + 2026-12-04 按题库口径补录 **126** 题
- **1** 题（排练 20135）平台判题端始终报 `code 10102`，拿不到评分，属平台侧异常，不是算法未通过
- 提交语言：以 C++（`sol.cpp`）为主，Java / Python 版本只作参考实现
- 平台判题数据 **178** 组，落在 **161** 个目录的 `samples/judge*.in|out`，与官方样例分开存放

每题 README 的「OJ 实测」一节写的是同一份结论，索引只是汇总。

## 记录规则

1. **不写提交 id**。平台返回的提交记录 id 属于账号数据，一律不入库；只记得分（100%）与卡在哪几个测试点。历史提交里出现过的一并清理，复跑时现查即可。
2. 不写账号、cookie、token、手机号等登录态信息，判题结论只保留「题号 + 得分 + 卡点」。
3. 100% 就是 100%，不把 90% 写成通过；没拿到评分就写「未取得评测结果」并说明原因。
4. 提交 id 只在本机跑批日志里用于自查，写文档前删掉。

## 原有 100% 通过（381 题）

| 题目 | 题号 | 位置 | 结果 |
| --- | --- | --- | --- |
| 积木 | 163 | lanqiao/national/cpp-a/2021/10-积木 | **100%** |
| 回文日期 | 348 | lanqiao/provincial/cpp-a/2020/06-回文日期<br>lanqiao/provincial/cpp-b/2020/08-回文日期 | **100%** |
| 成绩分析 | 497 | lanqiao/provincial/cpp-a/2020/05-成绩分析 | **100%** |
| 子串分值 | 499 | lanqiao/provincial/cpp-a/2020/07-子串分值 | **100%** |
| 字串排序 | 501 | lanqiao/provincial/cpp-a/2020/08-字串排序<br>lanqiao/provincial/cpp-b/2020/01-字串排序 | **100%** |
| 成绩统计 | 502 | lanqiao/provincial/cpp-b/2020/07-成绩统计 | **100%** |
| 平面切分 | 503 | lanqiao/provincial/cpp-b/2020/10-平面切分 | **100%** |
| 扫雷 | 549 | lanqiao/provincial/cpp-b/2022/08-扫雷 | **100%** |
| 门牌制作 | 592 | lanqiao/provincial/cpp-a/2020/01-门牌制作<br>lanqiao/provincial/cpp-b/2020/02-门牌制作 | **100%** |
| 既约分数 | 593 | lanqiao/provincial/cpp-a/2020/02-既约分数<br>lanqiao/provincial/cpp-b/2020/03-既约分数 | **100%** |
| 蛇形填数 | 594 | lanqiao/provincial/cpp-a/2020/03-蛇形填数<br>lanqiao/provincial/cpp-b/2020/04-蛇形填数 | **100%** |
| 七段码 | 595 | lanqiao/provincial/cpp-a/2020/04-七段码<br>lanqiao/provincial/cpp-b/2020/06-七段码 | **100%** |
| 平面分割 | 596 | lanqiao/provincial/cpp-a/2020-2/01-平面分割 | **100%** |
| 跑步锻炼 | 597 | lanqiao/provincial/cpp-b/2020/05-跑步锻炼 | **100%** |
| 最大公约数 | 1006 | lanqiao/national/cpp-a/2022/04-最大公约数 | **100%** |
| 扩散 | 1019 | lanqiao/national/cpp-b/2020/02-扩散<br>lanqiao/national/cpp-c/2020/03-扩散 | **100%** |
| 阶乘约数 | 1020 | lanqiao/national/cpp-b/2020/03-阶乘约数<br>lanqiao/national/cpp-c/2020/04-阶乘约数 | **100%** |
| 本质上升序列 | 1021 | lanqiao/national/cpp-a/2020/10-本质上升序列<br>lanqiao/national/cpp-b/2020/10-本质上升序列<br>lanqiao/national/cpp-c/2020/10-本质上升序列 | **100%** |
| 玩具蛇 | 1022 | lanqiao/national/cpp-a/2020/03-玩具蛇<br>lanqiao/national/cpp-b/2020/04-玩具蛇 | **100%** |
| 皮亚诺曲线距离 | 1023 | lanqiao/national/cpp-a/2020/04-皮亚诺曲线距离<br>lanqiao/national/cpp-b/2020/05-皮亚诺曲线距离<br>lanqiao/national/cpp-c/2020/07-皮亚诺曲线距离 | **100%** |
| 游园安排 | 1024 | lanqiao/national/cpp-b/2020/06-游园安排 | **100%** |
| 答疑 | 1025 | lanqiao/national/cpp-a/2020/06-答疑<br>lanqiao/national/cpp-b/2020/07-答疑<br>lanqiao/national/cpp-c/2020/09-答疑 | **100%** |
| 出租车 | 1026 | lanqiao/national/cpp-a/2020/05-出租车<br>lanqiao/national/cpp-b/2020/08-出租车 | **100%** |
| 质数行者 | 1027 | lanqiao/national/cpp-b/2020/09-质数行者 | **100%** |
| 合数个数 | 1028 | lanqiao/national/cpp-a/2020/01-合数个数<br>lanqiao/national/cpp-c/2020/02-合数个数 | **100%** |
| 天干地支 | 1029 | lanqiao/national/cpp-c/2020/05-天干地支 | **100%** |
| 子串分值和 | 1037 | lanqiao/provincial/cpp-b/2020/09-子串分值和 | **100%** |
| 咫尺天涯 | 1039 | lanqiao/national/cpp-a/2020/02-咫尺天涯 | **100%** |
| 蓝跳跳 | 1048 | lanqiao/national/cpp-a/2020/08-蓝跳跳 | **100%** |
| 重复字符串 | 1049 | lanqiao/national/cpp-c/2020/06-重复字符串 | **100%** |
| 补给 | 1050 | lanqiao/national/cpp-c/2020/08-补给 | **100%** |
| 卡片 | 1443 | lanqiao/provincial/cpp-b/2021/02-卡片 | **100%** |
| 空间 | 1445 | lanqiao/provincial/cpp-b/2021/01-空间 | **100%** |
| 砝码称重 | 1447 | lanqiao/provincial/cpp-a/2021/06-砝码称重<br>lanqiao/provincial/cpp-b/2021/07-砝码称重 | **100%** |
| 直线 | 1449 | lanqiao/provincial/cpp-a/2021/02-直线<br>lanqiao/provincial/cpp-b/2021/03-直线 | **100%** |
| 异或数列 | 1450 | lanqiao/provincial/cpp-a/2021/07-异或数列 | **100%** |
| 左孩子右兄弟 | 1451 | lanqiao/provincial/cpp-a/2021/08-左孩子右兄弟 | **100%** |
| 时间显示 | 1452 | lanqiao/provincial/cpp-b/2021/06-时间显示 | **100%** |
| 括号序列 | 1456 | lanqiao/provincial/cpp-a/2021/09-括号序列<br>lanqiao/provincial/cpp-b/2021/10-括号序列 | **100%** |
| 杨辉三角形 | 1457 | lanqiao/provincial/cpp-b/2021/08-杨辉三角形 | **100%** |
| 双向排序 | 1458 | lanqiao/provincial/cpp-b/2021/09-双向排序 | **100%** |
| 分果果 | 1459 | lanqiao/provincial/cpp-a/2021/10-分果果 | **100%** |
| 路径 | 1460 | lanqiao/provincial/cpp-a/2021/04-路径<br>lanqiao/provincial/cpp-b/2021/05-路径 | **100%** |
| 回路计数 | 1462 | lanqiao/provincial/cpp-a/2021/05-回路计数 | **100%** |
| 货物摆放 | 1463 | lanqiao/provincial/cpp-a/2021/03-货物摆放<br>lanqiao/provincial/cpp-b/2021/04-货物摆放 | **100%** |
| 纯质数 | 1561 | lanqiao/national/cpp-a/2021/01-纯质数<br>lanqiao/national/cpp-b/2021/02-纯质数<br>lanqiao/national/cpp-c/2021/03-纯质数 | **100%** |
| 完全日期 | 1562 | lanqiao/national/cpp-a/2021/02-完全日期<br>lanqiao/national/cpp-b/2021/03-完全日期<br>lanqiao/national/cpp-c/2021/04-完全日期 | **100%** |
| 最小权值 | 1563 | lanqiao/national/cpp-a/2021/03-最小权值<br>lanqiao/national/cpp-b/2021/04-最小权值<br>lanqiao/national/cpp-c/2021/05-最小权值 | **100%** |
| 覆盖 | 1564 | lanqiao/national/cpp-a/2021/04-覆盖 | **100%** |
| 带宽 | 1565 | lanqiao/national/cpp-b/2021/01-带宽<br>lanqiao/national/cpp-c/2021/02-带宽 | **100%** |
| 整数范围 | 1566 | lanqiao/national/cpp-c/2021/01-整数范围 | **100%** |
| 翻转括号序列 | 1589 | lanqiao/national/cpp-a/2021/08-翻转括号序列<br>lanqiao/national/cpp-b/2021/09-翻转括号序列 | **100%** |
| 大写 | 1590 | lanqiao/national/cpp-b/2021/05-大写<br>lanqiao/national/cpp-c/2021/06-大写 | **100%** |
| 123 | 1591 | lanqiao/national/cpp-a/2021/05-123<br>lanqiao/national/cpp-b/2021/06-123<br>lanqiao/national/cpp-c/2021/07-123 | **100%** |
| 异或变换 | 1592 | lanqiao/national/cpp-a/2021/06-异或变换<br>lanqiao/national/cpp-b/2021/07-异或变换<br>lanqiao/national/cpp-c/2021/08-异或变换 | **100%** |
| 二进制问题 | 1593 | lanqiao/national/cpp-b/2021/08-二进制问题<br>lanqiao/national/cpp-c/2021/10-二进制问题 | **100%** |
| 异或三角 | 1594 | lanqiao/national/cpp-a/2021/09-异或三角<br>lanqiao/national/cpp-b/2021/10-异或三角 | **100%** |
| 巧克力 | 1596 | lanqiao/national/cpp-c/2021/09-巧克力 | **100%** |
| 出差 | 1787 | lanqiao/national/cpp-b/2022/05-出差 | **100%** |
| 裁纸刀 | 2060 | lanqiao/provincial/cpp-a/2022/01-裁纸刀 | **100%** |
| 灭鼠先锋 | 2061 | lanqiao/provincial/cpp-a/2022/02-灭鼠先锋 | **100%** |
| 选数异或 | 2081 | lanqiao/provincial/cpp-a/2022/04-选数异或 | **100%** |
| 爬树的甲壳虫 | 2085 | lanqiao/provincial/cpp-a/2022/05-爬树的甲壳虫 | **100%** |
| 最长不下降子序列 | 2088 | lanqiao/provincial/cpp-a/2022/07-最长不下降子序列 | **100%** |
| 扫描游戏 | 2089 | lanqiao/provincial/cpp-a/2022/08-扫描游戏 | **100%** |
| 数的拆分 | 2090 | lanqiao/provincial/cpp-a/2022/09-数的拆分 | **100%** |
| 推导部分和 | 2094 | lanqiao/provincial/cpp-a/2022/10-推导部分和 | **100%** |
| 九进制转十进制 | 2095 | lanqiao/provincial/cpp-b/2022/01-九进制转十进制 | **100%** |
| 顺子日期 | 2096 | lanqiao/provincial/cpp-b/2022/02-顺子日期 | **100%** |
| 青蛙过河 | 2097 | lanqiao/provincial/cpp-a/2022/06-青蛙过河 | **100%** |
| 刷题统计 | 2098 | lanqiao/provincial/cpp-b/2022/03-刷题统计 | **100%** |
| 修剪灌木 | 2107 | lanqiao/provincial/cpp-b/2022/04-修剪灌木 | **100%** |
| X 进制减法 | 2108 | lanqiao/provincial/cpp-b/2022/05-X-进制减法 | **100%** |
| 统计子矩阵 | 2109 | lanqiao/provincial/cpp-b/2022/06-统计子矩阵 | **100%** |
| 积木画 | 2110 | lanqiao/provincial/cpp-b/2022/07-积木画 | **100%** |
| 李白打酒加强版 | 2114 | lanqiao/provincial/cpp-b/2022/09-李白打酒加强版 | **100%** |
| 砍竹子 | 2117 | lanqiao/provincial/cpp-b/2022/10-砍竹子 | **100%** |
| 小蓝与钥匙 | 2167 | lanqiao/national/cpp-a/2022/01-小蓝与钥匙 | **100%** |
| 排列距离 | 2168 | lanqiao/national/cpp-a/2022/02-排列距离 | **100%** |
| 内存空间 | 2170 | lanqiao/national/cpp-a/2022/03-内存空间<br>lanqiao/national/cpp-c/2022/04-内存空间 | **100%** |
| owo | 2176 | lanqiao/national/cpp-a/2022/05-owo | **100%** |
| 环境治理 | 2178 | lanqiao/national/cpp-a/2022/06-环境治理 | **100%** |
| 选素数 | 2179 | lanqiao/national/cpp-a/2022/07-选素数 | **100%** |
| 替换字符 | 2180 | lanqiao/national/cpp-a/2022/08-替换字符<br>lanqiao/national/cpp-c/2022/10-替换字符 | **100%** |
| 2022 | 2186 | lanqiao/national/cpp-b/2022/01-2022 | **100%** |
| 钟表 | 2188 | lanqiao/national/cpp-b/2022/02-钟表 | **100%** |
| 卡牌 | 2191 | lanqiao/national/cpp-b/2022/03-卡牌 | **100%** |
| 括号序列树 | 2192 | lanqiao/national/cpp-a/2022/10-括号序列树 | **100%** |
| 费用报销 | 2195 | lanqiao/national/cpp-b/2022/06-费用报销 | **100%** |
| 故障 | 2197 | lanqiao/national/cpp-b/2022/07-故障 | **100%** |
| 机房 | 2198 | lanqiao/national/cpp-b/2022/08-机房 | **100%** |
| 搬砖 | 2201 | lanqiao/national/cpp-b/2022/10-搬砖 | **100%** |
| 斐波那契与 7 | 2204 | lanqiao/national/cpp-c/2022/01-斐波那契与7 | **100%** |
| 取模 | 2206 | lanqiao/national/cpp-c/2022/03-取模 | **100%** |
| 斐波那契数组 | 2207 | lanqiao/national/cpp-c/2022/05-斐波那契数组 | **100%** |
| 近似 GCD | 2209 | lanqiao/national/cpp-c/2022/06-近似gcd | **100%** |
| 数组个数 | 2210 | lanqiao/national/cpp-c/2022/07-数组个数 | **100%** |
| 六六大顺 | 2211 | lanqiao/national/cpp-c/2022/08-六六大顺 | **100%** |
| 打折 | 2213 | lanqiao/national/cpp-c/2022/09-打折 | **100%** |
| 限高杆 | 2357 | lanqiao/provincial/cpp-b/2020-3/08-限高杆 | **100%** |
| 数青蛙 | 2359 | lanqiao/provincial/cpp-b/2020-3/01-数青蛙 | **100%** |
| 车牌 | 2361 | lanqiao/provincial/cpp-b/2020-3/03-车牌 | **100%** |
| Fibonacci 集合 | 2362 | lanqiao/provincial/cpp-b/2020-3/04-Fibonacci-集合 | **100%** |
| 城邦 | 2363 | lanqiao/provincial/cpp-a/2021-2/04-城邦<br>lanqiao/provincial/cpp-b/2021-2/05-城邦 | **100%** |
| 求余 | 2365 | lanqiao/provincial/cpp-b/2021-2/01-求余 | **100%** |
| 双阶乘 | 2366 | lanqiao/provincial/cpp-a/2021-2/01-双阶乘<br>lanqiao/provincial/cpp-b/2021-2/02-双阶乘 | **100%** |
| 格点 | 2367 | lanqiao/provincial/cpp-a/2021-2/02-格点<br>lanqiao/provincial/cpp-b/2021-2/03-格点 | **100%** |
| 完全平方数 | 2374 | lanqiao/provincial/cpp-b/2021-2/08-完全平方数 | **100%** |
| 特殊年份 | 2377 | lanqiao/provincial/cpp-b/2021-2/06-特殊年份 | **100%** |
| 小平方 | 2378 | lanqiao/provincial/cpp-b/2021-2/07-小平方 | **100%** |
| 卡片 | 2383 | lanqiao/provincial/cpp-a/2021/01-卡片 | **100%** |
| 整数分解 | 2384 | lanqiao/provincial/cpp-a/2021-2/03-整数分解<br>lanqiao/provincial/cpp-b/2021-2/04-整数分解 | **100%** |
| 平方差 | 3213 | lanqiao/provincial/cpp-a/2023/03-平方差 | **100%** |
| 幸运数 | 3491 | lanqiao/provincial/cpp-a/2023/01-幸运数 | **100%** |
| 日期统计 | 3492 | lanqiao/provincial/cpp-b/2023/01-日期统计 | **100%** |
| 求和 | 3493 | lanqiao/provincial/cpp-a/2022/03-求和<br>lanqiao/provincial/cpp-c/2023/01-求和 | **100%** |
| 工作时长 | 3494 | lanqiao/provincial/cpp-c/2023/02-工作时长 | **100%** |
| 有奖问答 | 3497 | lanqiao/provincial/cpp-a/2023/02-有奖问答 | **100%** |
| 01 串的熵 | 3498 | lanqiao/provincial/cpp-b/2023/02-01串的熵 | **100%** |
| 更小的数 | 3503 | lanqiao/provincial/cpp-a/2023/04-更小的数 | **100%** |
| 颜色平衡树 | 3504 | lanqiao/provincial/cpp-a/2023/05-颜色平衡树 | **100%** |
| 买瓜 | 3505 | lanqiao/provincial/cpp-a/2023/06-买瓜 | **100%** |
| 网络稳定性 | 3506 | lanqiao/provincial/cpp-a/2023/07-网络稳定性 | **100%** |
| 异或和之和 | 3507 | lanqiao/provincial/cpp-a/2023/08-异或和之和 | **100%** |
| 像素放置 | 3508 | lanqiao/provincial/cpp-a/2023/09-像素放置 | **100%** |
| 翻转硬币 | 3509 | lanqiao/provincial/cpp-a/2023/10-翻转硬币 | **100%** |
| 冶炼金属 | 3510 | lanqiao/provincial/cpp-b/2023/03-冶炼金属 | **100%** |
| 飞机降落 | 3511 | lanqiao/provincial/cpp-b/2023/04-飞机降落 | **100%** |
| 接龙数列 | 3512 | lanqiao/provincial/cpp-b/2023/05-接龙数列 | **100%** |
| 岛屿个数 | 3513 | lanqiao/provincial/cpp-b/2023/06-岛屿个数 | **100%** |
| 子串简写 | 3514 | lanqiao/provincial/cpp-b/2023/07-子串简写 | **100%** |
| 整数删除 | 3515 | lanqiao/provincial/cpp-b/2023/08-整数删除 | **100%** |
| 景区导游 | 3516 | lanqiao/provincial/cpp-b/2023/09-景区导游 | **100%** |
| 砍树 | 3517 | lanqiao/provincial/cpp-b/2023/10-砍树 | **100%** |
| 三国游戏 | 3518 | lanqiao/provincial/cpp-c/2023/03-三国游戏 | **100%** |
| 填充 | 3519 | lanqiao/provincial/cpp-c/2023/04-填充 | **100%** |
| 翻转 | 3520 | lanqiao/provincial/cpp-c/2023/05-翻转 | **100%** |
| 子矩阵 | 3521 | lanqiao/provincial/cpp-c/2023/06-子矩阵 | **100%** |
| 互质数的个数 | 3522 | lanqiao/provincial/cpp-c/2023/07-互质数的个数 | **100%** |
| 异或和之差 | 3524 | lanqiao/provincial/cpp-c/2023/08-异或和之差 | **100%** |
| 公因数匹配 | 3525 | lanqiao/provincial/cpp-c/2023/09-公因数匹配 | **100%** |
| 子树的大小 | 3526 | lanqiao/provincial/cpp-c/2023/10-子树的大小 | **100%** |
| 抽奖活动 | 8602 | lanqiao/provincial/grad/2026/20-抽奖活动 | **100%** |
| 荒岛探测 | 17033 | lanqiao/provincial/cpp-a/2020/09-荒岛探测 | **100%** |
| 圆上的连线 | 17094 | lanqiao/national/cpp-a/2023/01-圆上的连线 | **100%** |
| 2023 次方 | 17095 | lanqiao/national/cpp-a/2023/02-2023次方 | **100%** |
| 切割 | 17096 | lanqiao/national/cpp-a/2023/03-切割 | **100%** |
| XYZ | 17097 | lanqiao/national/cpp-a/2023/04-XYZ | **100%** |
| 第 K 小的和 | 17098 | lanqiao/national/cpp-a/2023/05-第K小的和 | **100%** |
| 相连的边 | 17099 | lanqiao/national/cpp-a/2023/06-相连的边 | **100%** |
| 01 游戏 | 17100 | lanqiao/national/cpp-a/2023/07-01游戏 | **100%** |
| 子串 | 17101 | lanqiao/national/cpp-a/2023/08-子串 | **100%** |
| 树上的路径 | 17102 | lanqiao/national/cpp-a/2023/09-树上的路径 | **100%** |
| 迷宫探险 | 17103 | lanqiao/national/cpp-a/2023/10-迷宫探险 | **100%** |
| 子2023 | 17104 | lanqiao/national/cpp-b/2023/01-子2023 | **100%** |
| 双子数 | 17105 | lanqiao/national/cpp-b/2023/02-双子数 | **100%** |
| 合并数列 | 17106 | lanqiao/national/cpp-b/2023/04-合并数列 | **100%** |
| 数三角 | 17107 | lanqiao/national/cpp-b/2023/05-数三角 | **100%** |
| 删边问题 | 17108 | lanqiao/national/cpp-b/2023/06-删边问题 | **100%** |
| AB 路线 | 17109 | lanqiao/national/cpp-b/2023/07-AB路线 | **100%** |
| 抓娃娃 | 17110 | lanqiao/national/cpp-b/2023/08-抓娃娃 | **100%** |
| 拼数字 | 17111 | lanqiao/national/cpp-b/2023/09-拼数字 | **100%** |
| 逃跑 | 17112 | lanqiao/national/cpp-b/2023/10-逃跑 | **100%** |
| 跑步计划 | 17113 | lanqiao/national/cpp-c/2023/01-跑步计划 | **100%** |
| 残缺的数字 | 17114 | lanqiao/national/cpp-c/2023/02-残缺的数字 | **100%** |
| 定时任务 | 17115 | lanqiao/national/cpp-c/2023/04-定时任务 | **100%** |
| 2023 | 17116 | lanqiao/national/cpp-c/2023/05-2023 | **100%** |
| 火车运输 | 17117 | lanqiao/national/cpp-c/2023/06-火车运输<br>lanqiao/national/grad/2023/15-火车运输 | **100%** |
| 走方格 | 17118 | lanqiao/national/cpp-c/2023/07-走方格 | **100%** |
| 质数排序 | 17119 | lanqiao/national/cpp-c/2023/09-质数排序<br>lanqiao/national/grad/2023/13-质数排序 | **100%** |
| 选段排序 | 17120 | lanqiao/national/cpp-c/2023/10-选段排序<br>lanqiao/national/grad/2023/09-选段排序 | **100%** |
| 混乘数字 | 17121 | lanqiao/national/grad/2023/01-混乘数字 | **100%** |
| 钉板上的正方形 | 17122 | lanqiao/national/grad/2023/02-钉板上的正方形 | **100%** |
| 躲炮弹 | 17123 | lanqiao/national/grad/2023/04-躲炮弹 | **100%** |
| 连续数组 | 17125 | lanqiao/national/grad/2023/07-连续数组 | **100%** |
| 单词分类 | 17126 | lanqiao/national/grad/2023/08-单词分类 | **100%** |
| 游戏的得分 | 17127 | lanqiao/national/grad/2023/10-游戏的得分 | **100%** |
| X质数 | 17128 | lanqiao/national/grad/2023/11-X质数 | **100%** |
| 最大算式 | 17130 | lanqiao/national/grad/2023/12-最大算式 | **100%** |
| 等腰三角形 | 17131 | lanqiao/national/grad/2023/16-等腰三角形 | **100%** |
| 互质 | 17132 | lanqiao/provincial/cpp-b/2020-3/02-互质 | **100%** |
| 最长同类子串 | 17141 | lanqiao/national/grad/2023/14-最长同类子串 | **100%** |
| 整数变换 | 17151 | lanqiao/national/cpp-c/2023/03-整数变换<br>lanqiao/national/grad/2023/03-整数变换 | **100%** |
| 最大区间 | 17152 | lanqiao/national/cpp-c/2023/08-最大区间<br>lanqiao/national/grad/2023/05-最大区间 | **100%** |
| 班级活动 | 17153 | lanqiao/national/cpp-b/2023/03-班级活动 | **100%** |
| 五子棋对弈 | 19694 | lanqiao/provincial/cpp-a/2024/01-五子棋对弈 | **100%** |
| 握手问题 | 19695 | lanqiao/provincial/cpp-b/2024/01-握手问题 | **100%** |
| 拼正方形 | 19696 | lanqiao/provincial/cpp-c/2024/01-拼正方形 | **100%** |
| 劲舞团 | 19697 | lanqiao/provincial/cpp-c/2024/02-劲舞团<br>lanqiao/provincial/grad/2024/01-劲舞团 | **100%** |
| 召唤数学精灵 | 19700 | lanqiao/provincial/grad/2024/02-召唤数学精灵 | **100%** |
| 训练士兵 | 19703 | lanqiao/provincial/cpp-a/2024/02-训练士兵 | **100%** |
| 团建 | 19704 | lanqiao/provincial/cpp-a/2024/03-团建 | **100%** |
| 成绩统计 | 19705 | lanqiao/provincial/cpp-a/2024/04-成绩统计 | **100%** |
| 因数计数 | 19706 | lanqiao/provincial/cpp-a/2024/05-因数计数 | **100%** |
| 零食采购 | 19707 | lanqiao/provincial/cpp-a/2024/06-零食采购 | **100%** |
| 封印宝石 | 19708 | lanqiao/provincial/cpp-a/2024/07-封印宝石 | **100%** |
| 好数 | 19709 | lanqiao/provincial/cpp-b/2024/03-好数 | **100%** |
| R 格式 | 19710 | lanqiao/provincial/cpp-b/2024/04-R-格式 | **100%** |
| 宝石组合 | 19711 | lanqiao/provincial/cpp-b/2024/05-宝石组合 | **100%** |
| 数字接龙 | 19712 | lanqiao/provincial/cpp-b/2024/06-数字接龙 | **100%** |
| 拔河 | 19713 | lanqiao/provincial/cpp-b/2024/07-拔河 | **100%** |
| 数字诗意 | 19714 | lanqiao/provincial/cpp-c/2024/03-数字诗意 | **100%** |
| 回文数组 | 19715 | lanqiao/provincial/cpp-c/2024/05-回文数组 | **100%** |
| 商品库存管理 | 19716 | lanqiao/provincial/cpp-c/2024/06-商品库存管理<br>lanqiao/provincial/grad/2024/09-商品库存管理 | **100%** |
| 挖矿 | 19717 | lanqiao/provincial/cpp-c/2024/07-挖矿<br>lanqiao/provincial/grad/2024/05-挖矿 | **100%** |
| 回文字符串 | 19718 | lanqiao/provincial/cpp-c/2024/08-回文字符串<br>lanqiao/provincial/grad/2024/11-回文字符串 | **100%** |
| 吊坠 | 19719 | lanqiao/provincial/grad/2024/04-吊坠 | **100%** |
| 智力测试 | 19720 | lanqiao/provincial/grad/2024/06-智力测试 | **100%** |
| 最大异或结点 | 19721 | lanqiao/provincial/grad/2024/07-最大异或结点 | **100%** |
| 砍柴 | 19722 | lanqiao/provincial/grad/2024/10-砍柴 | **100%** |
| 小球反弹 | 19732 | lanqiao/provincial/cpp-b/2024/02-小球反弹 | **100%** |
| 封闭图形个数 | 19733 | lanqiao/provincial/cpp-c/2024/04-封闭图形个数<br>lanqiao/provincial/grad/2024/03-封闭图形个数 | **100%** |
| 植物生命力 | 19734 | lanqiao/provincial/grad/2024/08-植物生命力 | **100%** |
| 艺术与篮球 | 19937 | lanqiao/provincial/cpp-a/2024/08-艺术与篮球 | **100%** |
| 床底取牌 | 20113 | lanqiao/national/grad/2024/02-床底取牌 | **100%** |
| 存钱 | 20114 | lanqiao/national/cpp-c/2024/03-存钱<br>lanqiao/national/grad/2024/11-存钱 | **100%** |
| 分割字符串 | 20118 | lanqiao/national/grad/2024/21-分割字符串 | **100%** |
| 汉字田 | 20122 | lanqiao/national/cpp-c/2024/01-汉字田<br>lanqiao/national/grad/2024/01-汉字田 | **100%** |
| 合并小球 | 20123 | lanqiao/national/grad/2024/23-合并小球 | **100%** |
| 合法密码 | 20124 | lanqiao/national/cpp-b/2024/01-合法密码 | **100%** |
| 基因组合 | 20125 | lanqiao/national/cpp-c/2024/09-基因组合 | **100%** |
| 记事本 | 20128 | lanqiao/national/grad/2024/20-记事本 | **100%** |
| 进制判断 | 20130 | lanqiao/national/cpp-c/2024/04-进制判断 | **100%** |
| 立定跳远 | 20132 | lanqiao/national/cpp-b/2024/04-立定跳远 | **100%** |
| 蚂蚁开会 | 20133 | lanqiao/national/cpp-b/2024/03-蚂蚁开会 | **100%** |
| 设置密码 | 20140 | lanqiao/national/grad/2024/03-设置密码 | **100%** |
| 深度优先搜索 | 20141 | lanqiao/national/grad/2024/22-深度优先搜索 | **100%** |
| 生成树问题 | 20142 | lanqiao/national/grad/2024/17-生成树问题 | **100%** |
| 树的结点值 | 20143 | lanqiao/national/cpp-c/2024/10-树的结点值<br>lanqiao/national/grad/2024/07-树的结点值 | **100%** |
| 数位翻转 | 20145 | lanqiao/national/cpp-b/2024/06-数位翻转 | **100%** |
| 瞬移 | 20147 | lanqiao/national/grad/2024/06-瞬移 | **100%** |
| 套手镯 | 20148 | lanqiao/national/cpp-b/2024/08-套手镯 | **100%** |
| 挑苹果 | 20150 | lanqiao/national/cpp-c/2024/06-挑苹果<br>lanqiao/national/grad/2024/19-挑苹果 | **100%** |
| 跳石头 | 20151 | lanqiao/national/cpp-b/2024/09-跳石头 | **100%** |
| 兔子集结 | 20152 | lanqiao/national/cpp-a/2024/03-兔子集结 | **100%** |
| 下一次相遇 | 20153 | lanqiao/national/cpp-a/2024/01-下一次相遇 | **100%** |
| 限流器 | 20154 | lanqiao/national/grad/2024/04-限流器 | **100%** |
| 修改数位 | 20155 | lanqiao/national/grad/2024/05-修改数位 | **100%** |
| 旋转九宫格 | 20156 | lanqiao/national/cpp-a/2024/04-旋转九宫格 | **100%** |
| 选数概率 | 20157 | lanqiao/national/cpp-b/2024/02-选数概率 | **100%** |
| 循环位运算 | 20158 | lanqiao/national/cpp-c/2024/08-循环位运算<br>lanqiao/national/grad/2024/14-循环位运算 | **100%** |
| 药剂 | 20160 | lanqiao/national/grad/2024/10-药剂 | **100%** |
| 异或路径 | 20161 | lanqiao/national/cpp-a/2024/09-异或路径 | **100%** |
| 重复的串 | 20165 | lanqiao/national/cpp-a/2024/07-重复的串 | **100%** |
| 最短路 | 20166 | lanqiao/national/grad/2024/15-最短路 | **100%** |
| 最小字符串 | 20167 | lanqiao/national/cpp-b/2024/05-最小字符串 | **100%** |
| 最长回文前后缀 | 20169 | lanqiao/national/cpp-b/2024/10-最长回文前后缀 | **100%** |
| 最长子段 | 20170 | lanqiao/national/cpp-a/2024/05-最长子段 | **100%** |
| gcd 与 lcm | 20171 | lanqiao/national/cpp-a/2024/06-gcd与lcm | **100%** |
| 空间传送装置 | 20173 | lanqiao/national/grad/2024/18-空间传送装置 | **100%** |
| 六一儿童节 | 20174 | lanqiao/national/cpp-c/2024/02-六一儿童节 | **100%** |
| 数字与留言 | 20175 | lanqiao/national/grad/2024/16-数字与留言 | **100%** |
| 最强策略家 | 20176 | lanqiao/national/cpp-a/2024/08-最强策略家 | **100%** |
| 数星星 | 20261 | lanqiao/national/cpp-b/2024/07-数星星 | **100%** |
| 登山 | 20506 | lanqiao/provincial/cpp-c/2025/08-登山<br>lanqiao/provincial/grad/2025/11-登山 | **100%** |
| 甘蔗 | 20507 | lanqiao/provincial/grad/2025/07-甘蔗 | **100%** |
| 扫地机器人 | 20509 | lanqiao/provincial/cpp-a/2025/08-扫地机器人 | **100%** |
| 装修报价 | 20510 | lanqiao/provincial/cpp-b/2025/08-装修报价 | **100%** |
| 原料采购 | 20511 | lanqiao/provincial/grad/2025/08-原料采购 | **100%** |
| 地雷阵 | 20515 | lanqiao/provincial/cpp-a/2025/07-地雷阵 | **100%** |
| 生产车间 | 20516 | lanqiao/provincial/cpp-b/2025/07-生产车间 | **100%** |
| 01 串 | 20519 | lanqiao/provincial/grad/2025/06-01-串 | **100%** |
| 拼好数 | 20522 | lanqiao/provincial/cpp-c/2025/07-拼好数 | **100%** |
| 好串的数目 | 20524 | lanqiao/provincial/cpp-a/2025/06-好串的数目 | **100%** |
| 水质检测 | 20525 | lanqiao/provincial/cpp-b/2025/06-水质检测 | **100%** |
| 小说 | 20528 | lanqiao/provincial/grad/2025/09-小说 | **100%** |
| 倒水 | 20529 | lanqiao/provincial/cpp-c/2025/06-倒水 | **100%** |
| 黑客 | 20531 | lanqiao/provincial/cpp-a/2025/05-黑客 | **100%** |
| 画展布置 | 20532 | lanqiao/provincial/cpp-b/2025/05-画展布置 | **100%** |
| 冷热数据队列 | 20533 | lanqiao/provincial/cpp-c/2025/05-冷热数据队列<br>lanqiao/provincial/grad/2025/05-冷热数据队列 | **100%** |
| 红黑树 | 20537 | lanqiao/provincial/cpp-a/2025/04-红黑树 | **100%** |
| 产值调整 | 20538 | lanqiao/provincial/cpp-b/2025/04-产值调整 | **100%** |
| 最短距离 | 20539 | lanqiao/provincial/cpp-c/2025/04-最短距离 | **100%** |
| 最大数字 | 20540 | lanqiao/provincial/grad/2025/04-最大数字 | **100%** |
| 抽奖 | 20544 | lanqiao/provincial/cpp-a/2025/03-抽奖 | **100%** |
| 可分解的正整数 | 20545 | lanqiao/provincial/cpp-b/2025/03-可分解的正整数 | **100%** |
| 变换数组 | 20546 | lanqiao/provincial/grad/2025/03-变换数组 | **100%** |
| 黑白棋 | 20549 | lanqiao/provincial/cpp-a/2025/02-黑白棋 | **100%** |
| 客流量上限 | 20550 | lanqiao/provincial/cpp-b/2025/02-客流量上限 | **100%** |
| 2025 | 20551 | lanqiao/provincial/cpp-c/2025/02-2025 | **100%** |
| IPv6 | 20552 | lanqiao/provincial/grad/2025/02-IPv6 | **100%** |
| 脉冲强度之和 | 20555 | lanqiao/provincial/cpp-b/2025-2/02-脉冲强度之和 | **100%** |
| 寻找质数 | 20557 | lanqiao/provincial/cpp-a/2025/01-寻找质数 | **100%** |
| 移动距离 | 20558 | lanqiao/provincial/cpp-b/2025/01-移动距离 | **100%** |
| 数位倍数 | 20559 | lanqiao/provincial/cpp-c/2025/01-数位倍数<br>lanqiao/provincial/grad/2025/01-数位倍数 | **100%** |
| 偏蓝 | 20561 | lanqiao/provincial/grad/2025/10-偏蓝 | **100%** |
| 2025 图形 | 20562 | lanqiao/provincial/cpp-c/2025/03-2025图形 | **100%** |
| 耗时最短的路径 | 21208 | lanqiao/national/grad/2025/16-耗时最短的路径 | **100%** |
| 整齐的数 | 21209 | lanqiao/national/cpp-c/2025/10-整齐的数 | **100%** |
| 正方形构造 | 21210 | lanqiao/national/cpp-c/2025/08-正方形构造<br>lanqiao/national/grad/2025/06-正方形构造 | **100%** |
| 数字配对 | 21211 | lanqiao/national/cpp-c/2025/05-数字配对<br>lanqiao/national/grad/2025/04-数字配对 | **100%** |
| 杨辉三角 | 21212 | lanqiao/national/cpp-c/2025/09-杨辉三角<br>lanqiao/national/grad/2025/08-杨辉三角 | **100%** |
| 巡逻 | 21213 | lanqiao/national/grad/2025/15-巡逻 | **100%** |
| 哨兵 | 21214 | lanqiao/national/grad/2025/14-哨兵 | **100%** |
| 特殊整数对的数量 | 21215 | lanqiao/national/grad/2025/11-特殊整数对的数量 | **100%** |
| 心意 | 21216 | lanqiao/national/grad/2025/17-心意 | **100%** |
| 山峰子序列 | 21217 | lanqiao/national/grad/2025/09-山峰子序列 | **100%** |
| 网络流量监控 | 21218 | lanqiao/national/grad/2025/07-网络流量监控 | **100%** |
| 数列染色 | 21219 | lanqiao/national/cpp-c/2025/07-数列染色 | **100%** |
| 宗门大比 | 21221 | lanqiao/national/cpp-c/2025/06-宗门大比<br>lanqiao/national/grad/2025/05-宗门大比 | **100%** |
| 倒排索引 | 21222 | lanqiao/national/grad/2025/19-倒排索引 | **100%** |
| 拔河 | 21223 | lanqiao/national/cpp-c/2025/02-拔河<br>lanqiao/national/grad/2025/02-拔河 | **100%** |
| 最大周长 | 21224 | lanqiao/national/cpp-c/2025/01-最大周长<br>lanqiao/national/grad/2025/01-最大周长 | **100%** |
| 公路 | 21225 | lanqiao/national/cpp-a/2025/10-公路 | **100%** |
| 游戏 | 21226 | lanqiao/national/cpp-a/2025/09-游戏 | **100%** |
| 斐波那契数列 | 21227 | lanqiao/national/cpp-a/2025/08-斐波那契数列 | **100%** |
| 翻转硬币 | 21228 | lanqiao/national/cpp-a/2025/07-翻转硬币 | **100%** |
| 连锁反应 | 21229 | lanqiao/national/cpp-a/2025/06-连锁反应 | **100%** |
| 树 | 21230 | lanqiao/national/cpp-a/2025/05-树 | **100%** |
| 生日相遇问题 | 21231 | lanqiao/national/cpp-a/2025/04-生日相遇问题 | **100%** |
| 土地整平计划 | 21232 | lanqiao/national/cpp-a/2025/03-土地整平计划 | **100%** |
| OCR 校正 | 21233 | lanqiao/national/cpp-a/2025/01-OCR-校正 | **100%** |
| 黑球与白球 | 21234 | lanqiao/national/grad/2025/10-黑球与白球 | **100%** |
| 涂格子 | 21254 | lanqiao/national/cpp-b/2025/10-涂格子 | **100%** |
| 子串去重 | 21255 | lanqiao/national/cpp-b/2025/09-子串去重 | **100%** |
| 近似回文字符串 | 21256 | lanqiao/national/cpp-b/2025/08-近似回文字符串 | **100%** |
| 翻倍 | 21257 | lanqiao/national/cpp-b/2025/07-翻倍 | **100%** |
| 蓝桥星数字 | 21258 | lanqiao/national/cpp-b/2025/06-蓝桥星数字 | **100%** |
| 项链排列 | 21259 | lanqiao/national/cpp-b/2025/05-项链排列 | **100%** |
| 斐波那契字符串 | 21260 | lanqiao/national/cpp-b/2025/04-斐波那契字符串 | **100%** |
| 数字轮盘 | 21261 | lanqiao/national/cpp-b/2025/03-数字轮盘 | **100%** |
| 互质藏卡 | 21262 | lanqiao/national/cpp-b/2025/02-互质藏卡 | **100%** |
| 新型锁 | 21263 | lanqiao/national/cpp-b/2025/01-新型锁 | **100%** |
| 切换信号灯 | 21265 | lanqiao/national/grad/2025/18-切换信号灯 | **100%** |
| 小蓝的生日礼物 | 21266 | lanqiao/national/cpp-a/2025/02-小蓝的生日礼物 | **100%** |
| 铺设能源管道 | 21267 | lanqiao/national/cpp-c/2025/03-铺设能源管道<br>lanqiao/national/grad/2025/03-铺设能源管道 | **100%** |
| 打破规则 | 21268 | lanqiao/national/cpp-c/2025/04-打破规则<br>lanqiao/national/grad/2025/12-打破规则 | **100%** |
| LQ 聚合 | 21588 | lanqiao/provincial/cpp-b/2026/05-LQ-聚合 | **100%** |
| 2026的出现次数 | 21589 | lanqiao/provincial/cpp-c/2026/04-2026的出现次数<br>lanqiao/provincial/grad/2026/03-2026的出现次数 | **100%** |
| 二维码存储 | 21590 | lanqiao/provincial/cpp-c/2026/03-二维码存储 | **100%** |
| 人类识别审查 | 21591 | lanqiao/provincial/grad/2026/05-人类识别审查 | **100%** |
| 切割木材 | 21593 | lanqiao/provincial/cpp-a/2026/04-切割木材 | **100%** |
| 勇闯迷宫 | 21594 | lanqiao/provincial/grad/2026/16-勇闯迷宫 | **100%** |
| 单词合并 | 21596 | lanqiao/provincial/grad/2026/13-单词合并 | **100%** |
| 双碳战略 | 21597 | lanqiao/provincial/cpp-b/2026/02-双碳战略 | **100%** |
| 双人成行 | 21598 | lanqiao/provincial/grad/2026/21-双人成行 | **100%** |
| 回收处理 | 21601 | lanqiao/provincial/cpp-c/2026/08-回收处理 | **100%** |
| 均衡数 | 21602 | lanqiao/provincial/cpp-a/2026/01-均衡数 | **100%** |
| 基因研究 | 21603 | lanqiao/provincial/cpp-a/2026/08-基因研究 | **100%** |
| 基态坍缩 | 21604 | lanqiao/provincial/cpp-c/2026/06-基态坍缩<br>lanqiao/provincial/grad/2026/06-基态坍缩 | **100%** |
| 外卖配送 | 21605 | lanqiao/provincial/cpp-a/2026/06-外卖配送 | **100%** |
| 奇偶交换 | 21606 | lanqiao/provincial/grad/2026/15-奇偶交换 | **100%** |
| 平面选点 | 21615 | lanqiao/provincial/grad/2026/17-平面选点 | **100%** |
| 底层协议 | 21617 | lanqiao/provincial/grad/2026/19-底层协议 | **100%** |
| 应急布线 | 21618 | lanqiao/provincial/cpp-b/2026/06-应急布线 | **100%** |
| 循环右移 | 21619 | lanqiao/provincial/cpp-b/2026/03-循环右移 | **100%** |
| 小蓝的序列 | 21620 | lanqiao/provincial/grad/2026/12-小蓝的序列 | **100%** |
| 抓取卡牌 | 21621 | lanqiao/provincial/grad/2026/14-抓取卡牌 | **100%** |
| 拦截程序 | 21624 | lanqiao/provincial/cpp-a/2026/03-拦截程序 | **100%** |
| 纯粹魔药 | 21629 | lanqiao/provincial/cpp-c/2026/05-纯粹魔药 | **100%** |
| 理想温度 | 21630 | lanqiao/provincial/cpp-b/2026/07-理想温度 | **100%** |
| 综合应变指标 | 21631 | lanqiao/provincial/cpp-a/2026/07-综合应变指标<br>lanqiao/provincial/grad/2026/07-综合应变指标 | **100%** |
| 解题速度对决 | 21633 | lanqiao/provincial/grad/2026/18-解题速度对决 | **100%** |
| 蓝桥竞技 | 21634 | lanqiao/provincial/cpp-b/2026/04-蓝桥竞技 | **100%** |
| 读书计划 | 21635 | lanqiao/provincial/grad/2026/09-读书计划 | **100%** |
| 评测漏洞 | 21636 | lanqiao/provincial/grad/2026/04-评测漏洞 | **100%** |
| 读取指令 | 21637 | lanqiao/provincial/cpp-a/2026/05-读取指令<br>lanqiao/provincial/cpp-c/2026/07-读取指令 | **100%** |
| 足球训练 | 21640 | lanqiao/provincial/cpp-b/2026/08-足球训练 | **100%** |
| 连续打卡 | 21641 | lanqiao/provincial/grad/2026/11-连续打卡 | **100%** |
| 量子 2048 | 21642 | lanqiao/provincial/cpp-a/2026/02-量子-2048<br>lanqiao/provincial/cpp-c/2026/02-量子-2048<br>lanqiao/provincial/grad/2026/02-量子-2048 | **100%** |
| 购电优化 | 21643 | lanqiao/provincial/grad/2026/22-购电优化 | **100%** |
| 间歇性发射 | 21644 | lanqiao/provincial/grad/2026/10-间歇性发射 | **100%** |
| 通信链路 | 21646 | lanqiao/provincial/grad/2026/08-通信链路 | **100%** |
| 青春常数 | 21647 | lanqiao/provincial/cpp-b/2026/01-青春常数 | **100%** |
| 魔法矩阵能量值 | 21648 | lanqiao/provincial/cpp-c/2026/01-魔法矩阵能量值<br>lanqiao/provincial/grad/2026/01-魔法矩阵能量值 | **100%** |
| 安全路径 | 21776 | lanqiao/national/cpp-a/2026/04-安全路径 | **100%** |
| 灯带修补 | 21780 | lanqiao/national/cpp-b/2026/04-灯带修补 | **100%** |
| 多项式积分 | 21784 | lanqiao/national/cpp-a/2026/03-多项式积分 | **100%** |
| 方和质数 | 21785 | lanqiao/national/cpp-b/2026/08-方和质数 | **100%** |
| 核心任务调度 | 21787 | lanqiao/national/cpp-a/2026/07-核心任务调度 | **100%** |
| 密码提取 | 21791 | lanqiao/national/cpp-b/2026/05-密码提取 | **100%** |
| 魔法前缀 | 21792 | lanqiao/national/cpp-a/2026/08-魔法前缀 | **100%** |
| 奇偶校验排列 | 21793 | lanqiao/national/cpp-b/2026/03-奇偶校验排列 | **100%** |
| 神秘排列 | 21796 | lanqiao/national/cpp-a/2026/09-神秘排列 | **100%** |
| 实验数据 | 21797 | lanqiao/national/cpp-b/2026/07-实验数据 | **100%** |
| 密钥提取 | 21817 | lanqiao/national/cpp-a/2026/01-密钥提取 | **100%** |
| 货架换签 | 21818 | lanqiao/national/cpp-b/2026/09-货架换签 | **100%** |
| 生成派生码 | 21827 | lanqiao/national/cpp-b/2026/02-生成派生码 | **100%** |
| 生态廊道 | 21828 | lanqiao/national/cpp-a/2026/05-生态廊道 | **100%** |
| 玩具青蛙 | 21834 | lanqiao/national/cpp-b/2026/01-玩具青蛙 | **100%** |
| Token 词元 | 21842 | lanqiao/national/cpp-b/2026/06-Token-词元 | **100%** |

## 本轮转为 100%（15 题）

下表 15 道题原先是未满分项，2026-12 返工后**重新提交到蓝桥云课判题**，平台返回 `pass_rate=100`。改前得分是返工前的实测值。

| 题目 | 题号 | 位置 | 改前 | OJ 结果 |
| --- | --- | --- | --- | --- | --- |
| 奇偶覆盖 | 1040 | lanqiao/national/cpp-a/2020/07-奇偶覆盖 | 0% | **100%** |
| 冰山 | 1560 | lanqiao/national/cpp-a/2021/07-冰山 | 10% | **100%** |
| 三角序列 | 2182 | lanqiao/national/cpp-a/2022/09-三角序列 | 90% | **100%** |
| 最大数字 | 2193 | lanqiao/national/cpp-b/2022/04-最大数字 | 90% | **100%** |
| 齿轮 | 2200 | lanqiao/national/cpp-b/2022/09-齿轮 | 95% | **100%** |
| 小蓝做实验 | 2205 | lanqiao/national/cpp-c/2022/02-小蓝做实验 | 0% | **100%** |
| 彩色二叉树 | 17124 | lanqiao/national/grad/2023/06-彩色二叉树 | 10% | **100%** |
| 斗蛐蛐 | 20115 | lanqiao/national/grad/2024/09-斗蛐蛐 | 10% | **100%** |
| 儿童节快乐 | 20116 | lanqiao/national/cpp-a/2024/02-儿童节快乐 | 0% | **100%** |
| 集合的数量 | 20127 | lanqiao/national/cpp-c/2024/05-集合的数量<br>lanqiao/national/grad/2024/12-集合的数量 | 80% | **100%** |
| 数学题 | 20146 | lanqiao/national/cpp-a/2024/10-数学题 | 85% | **100%** |
| 特别的数组 | 20149 | lanqiao/national/cpp-c/2024/07-特别的数组<br>lanqiao/national/grad/2024/13-特别的数组 | 30% | **100%** |
| 上升序列构造 | 21220 | lanqiao/national/grad/2025/13-上升序列构造 | 35% | **100%** |
| 不互质游戏 | 21777 | lanqiao/national/cpp-a/2026/10-不互质游戏 | 50% | **100%** |
| 圆形灯环 | 21836 | lanqiao/national/cpp-a/2026/02-圆形灯环 | 0% | **100%** |

## 分批补做的 19 题（全部 100%）

2020 省赛 C 组、2021 省赛 C 组与 2020 国赛研究生组在早期批次里按洛谷题单整理，后来补做了 OJ 实测，结论都是 100%，单列在这里。

| 题目 | 题号 | 位置 | 结果 |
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
| 蓝肽子序列 | 1030 | lanqiao/national/grad/2020/01-蓝肽子序列 | **100%** |
| 画廊 | 1032 | lanqiao/national/grad/2020/02-画廊 | **100%** |
| 循环小数 | 1051 | lanqiao/national/grad/2020/03-循环小数 | **100%** |

## 仍未满分（1 题）

| 题目 | 题号 | 位置 | 得分 | 卡点 |
| --- | --- | --- | --- | --- |
| 排练 | 20135 | lanqiao/national/grad/2024/08-排练 | 0%（`code 10102`） | 平台判题端内部错误：三次提交均返回 `code 10102`，明细 `status=IE`、`pass_sample=0/0`、耗时与内存均为 0，取数接口 HTTP 400 无法回收用例。本地 `official1` 通过、n=1e5 大数据 280ms 输出 65505，代码侧无异常 |

## 怎么复跑

1. 进题目目录，`g++ -O2 -std=c++17 sol.cpp -o sol`（Java / Python 版本对应 `sol.java`、`sol.py`）
2. 用 `samples/judgeN.in` 喂进去，和 `judgeN.out` 对比；没判题数据的用 `officialN.*`
3. 想复核平台结果，按题号在蓝桥云课的提交记录里对照得分

## 几条实测经验

- 判题数据只对**未通过**的提交开放下载，一次一组，所以拿到 `judgeN.*` 的多是没过或正在攻的题
- 提交前必须先打开题目页，否则接口返回「未找到用户挑战记录」
- 题解区的公开代码不是满分保证，而且卡片标的语言经常是错的（标 Java 的点进去是 C++，标 C++ 的是 Python）：2026-12 这轮抓取里 16 道未满分题只有 11 道存在经原生语言提交验真的满分代码，其余仍需自研；1040 奇偶覆盖的题解区 12 份 C++ 全部 0%、Python 最高 90%，而扫描线实现实测 100%
- 平台 100% 也不等于算法在最坏范围站得住：拼数字（17111）判题 100%，但题面最大范围 $N,M\le10^6$ 的满分解法仍未定位，题目 README 照样标 ⚠️
- 排练（20135）是平台判题端报错（`code 10102`），所有提交都拿不到结果，与代码无关
- 100% 的题目不硬凑「最优解」的说法：能过就是能过，复杂度按实现如实写在题目 README

## 结果怎么用

- 列表里的位置是题目目录，点进去就是题面、思路、实现与验证记录
- 未满分的题保留现有实现并注明卡点，不把 90% 写成通过；这类题属于待攻克清单
- 判题数据、提交结论都随仓库走，换台机器也能离线复现调试

## 2026-12-04 本轮补齐：126 题全部 100%

按官方题库口径（蓝桥云课 C/C++ 分类 1118 题，2020 年后 701 题）比对出的缺口，本轮逐题补题面 + 写解 + 提交判题，**126 题全部 AC 100%**，均已落目录（目录名 题号-题名，不代表卷面题序）。

- 2020 省模拟赛 22 题 → mock/2020/
- 2021 省模拟赛 33 题 → mock/2021/
- 2022 省赛 17 题 → provincial/cpp-c/2022/（2022 年省赛 A/B 组仓库已有完整 10 题，余下按 C 组归档）
- 2022 国赛 18 题 → national/grad/2022/
- 2022 模拟赛 30 题 → mock/2022/
- 2023 省模拟赛 3 题 → mock/2023/；2023 省赛 1 题 → provincial/grad/2023/
- 2020/2021 国赛 3 题（含 2 天数、和与乘积、积分缺考）→ national/grad/2020|2021/
- 其中 53 题的 C++ 实现取自题库题解区的 AC 代码，本地重编译后重新提交验证；1 题（2388 第几小）因分块写法在 n=1e5、m=2e5 上 1.5s 卡在超时边缘，改写为「离线离散化 + 树状数组套树状数组」，最坏 0.92s 通过
- 平台题面异常：**1603 积分** 题库题面与样例自相矛盾（同输入官方 dotcpp 判 4、题库写 18），题解区 0 条、提交记录 0 条，暂未落库，单列在此

| 题号 | 题目 | 归属 | 通过率 |
| --- | --- | --- | --- |
| 145 | 数位递增的数 | 2020 省模拟赛 | 100% |
| 146 | 三元组中心问题 | 2020 省模拟赛 | 100% |
| 148 | 音节判断 | 2020 省模拟赛 | 100% |
| 149 | 长草 | 2020 省模拟赛 | 100% |
| 150 | 序列计数 | 2020 省模拟赛 | 100% |
| 151 | 晚会节目单 | 2020 省模拟赛 | 100% |
| 152 | 反倍数 | 2020 省模拟赛 | 100% |
| 153 | 洁净数 | 2020 省模拟赛 | 100% |
| 154 | 凯撒加密 | 2020 省模拟赛 | 100% |
| 155 | 最大距离 | 2020 省模拟赛 | 100% |
| 156 | 螺旋矩阵 | 2020 省模拟赛 | 100% |
| 158 | 最长递增 | 2020 省模拟赛 | 100% |
| 159 | 摆动序列 | 2020 省模拟赛 | 100% |
| 160 | 字符计数 | 2020 省模拟赛 | 100% |
| 161 | 练功 | 2020 省模拟赛 | 100% |
| 162 | 通电 | 2020 省模拟赛 | 100% |
| 167 | 植树 | 2020 省模拟赛 | 100% |
| 541 | 合法日期 | 2021 省模拟赛 | 100% |
| 542 | 天数 | 2021 省模拟赛 | 100% |
| 543 | 最大间隙 | 2021 省模拟赛 | 100% |
| 544 | 删除字符 | 2021 省模拟赛 | 100% |
| 545 | 谈判 | 2021 省模拟赛 | 100% |
| 546 | 排列小球 | 2021 省模拟赛 | 100% |
| 547 | 平行四边形面积 | 2021 省模拟赛 | 100% |
| 548 | 时间加法 | 2021 省模拟赛 | 100% |
| 550 | 图像模糊 | 2021 省模拟赛 | 100% |
| 551 | 灌溉 | 2021 省模拟赛 | 100% |
| 552 | 受伤的皇后 | 2021 省模拟赛 | 100% |
| 553 | 跳跃 | 2021 省模拟赛 | 100% |
| 574 | 约数 | 2021 省模拟赛 | 100% |
| 576 | 公约数 | 2021 省模拟赛 | 100% |
| 577 | 数字位数 | 2021 省模拟赛 | 100% |
| 578 | 边数 | 2021 省模拟赛 | 100% |
| 579 | 点数 | 2021 省模拟赛 | 100% |
| 580 | 逆序对数 | 2021 省模拟赛 | 100% |
| 581 | IP地址 | 2021 省模拟赛 | 100% |
| 582 | 二进制表示 | 2021 省模拟赛 | 100% |
| 583 | 倍数 | 2021 省模拟赛 | 100% |
| 584 | 序列个数 | 2021 省模拟赛 | 100% |
| 585 | 距离和 | 2021 省模拟赛 | 100% |
| 586 | 换算 | 2020 省模拟赛 | 100% |
| 588 | 数字 9 | 2020 省模拟赛 | 100% |
| 589 | 叶结点数 | 2020 省模拟赛 | 100% |
| 590 | 合法括号序列 | 2020 省模拟赛 | 100% |
| 591 | 单词重排 | 2020 省模拟赛 | 100% |
| 1038 | 含 2 天数 | 2022 国赛/模拟赛等 | 100% |
| 1595 | 和与乘积 | 2022 国赛/模拟赛等 | 100% |
| 1597 | IP 补充 | 2021 省模拟赛 | 100% |
| 1598 | 2021 公约数 | 2021 省模拟赛 | 100% |
| 1601 | 编码 | 2021 省模拟赛 | 100% |
| 1602 | 出现最多的字符 | 2021 省模拟赛 | 100% |
| 1604 | 买铅笔 | 2021 省模拟赛 | 100% |
| 1605 | 直角三角形 | 2021 省模拟赛 | 100% |
| 1606 | 小秘密 | 2021 省模拟赛 | 100% |
| 1607 | 半递增序列 | 2021 省模拟赛 | 100% |
| 1608 | 人行道 | 2021 省模拟赛 | 100% |
| 1609 | 居中输出 | 2021 省模拟赛 | 100% |
| 2119 | 特殊时间 | 2022 省赛 | 100% |
| 2128 | 重新排序 | 2022 省赛 | 100% |
| 2130 | 重复的数 | 2022 省赛 | 100% |
| 2133 | GCD | 2022 省赛 | 100% |
| 2139 | 因数平方和 | 2022 省赛 | 100% |
| 2154 | 矩形拼接 | 2022 省赛 | 100% |
| 2155 | 质因数个数 | 2022 省赛 | 100% |
| 2215 | 交通信号 | 2022 国赛/模拟赛等 | 100% |
| 2216 | 图书借阅 | 2022 国赛 | 100% | 本机手写后实测 |
| 2217 | 重合次数 | 2022 国赛/模拟赛等 | 100% |
| 2218 | 数数 | 2022 国赛/模拟赛等 | 100% |
| 2219 | 左移右移 | 2022 国赛/模拟赛等 | 100% |
| 2220 | 窗口 | 2022 国赛 | 100% | 本机手写后实测 |
| 2222 | 迷宫 | 2022 国赛/模拟赛等 | 100% |
| 2223 | 背包与魔法 | 2022 国赛/模拟赛等 | 100% |
| 2224 | 修路 | 2022 国赛/模拟赛等 | 100% |
| 2225 | 围栏 | 2022 国赛/模拟赛等 | 100% |
| 2226 | 好数之和 | 2022 国赛/模拟赛等 | 100% |
| 2227 | 点亮 | 2022 国赛/模拟赛等 | 100% |
| 2228 | 宝石收集 | 2022 国赛/模拟赛等 | 100% |
| 2230 | 最少的1 | 2022 国赛/模拟赛等 | 100% |
| 2234 | 好等差数列 | 2022 国赛/模拟赛等 | 100% |
| 2235 | 小球称重 | 2022 国赛/模拟赛等 | 100% |
| 2239 | 火柴棒数字 | 2022 国赛/模拟赛等 | 100% |
| 2241 | 分石头 | 2022 国赛/模拟赛等 | 100% |
| 2263 | 最小表示 | 2022 国赛/模拟赛等 | 100% |
| 2264 | 全相等三角形 | 2022 国赛 | 100% | 本机手写后实测 |
| 2265 | 充电能量 | 2022 国赛/模拟赛等 | 100% |
| 2266 | 元音大写 | 2022 国赛/模拟赛等 | 100% |
| 2267 | 核酸天数 | 2022 国赛/模拟赛等 | 100% |
| 2268 | 矩阵拆分 | 2022 国赛/模拟赛等 | 100% |
| 2269 | 山谷 | 2022 国赛/模拟赛等 | 100% |
| 2270 | 项数 | 2022 国赛/模拟赛等 | 100% |
| 2271 | 跑步 | 2022 国赛/模拟赛等 | 100% |
| 2272 | 进制位数 | 2022 国赛/模拟赛等 | 100% |
| 2293 | 0 的个数 | 2022 国赛/模拟赛等 | 100% |
| 2296 | 6 个 0 | 2022 国赛/模拟赛等 | 100% |
| 2297 | 天数 | 2022 国赛/模拟赛等 | 100% |
| 2298 | 特殊的数 | 2022 国赛/模拟赛等 | 100% |
| 2299 | 数字和 | 2022 国赛/模拟赛等 | 100% |
| 2300 | 质数拆分 | 2022 国赛/模拟赛等 | 100% |
| 2301 | 文件拷贝时间 | 2022 国赛/模拟赛等 | 100% |
| 2302 | 单词去重 | 2022 国赛/模拟赛等 | 100% |
| 2303 | 补齐回文串 | 2022 国赛/模拟赛等 | 100% |
| 2304 | X 图形 | 2022 国赛/模拟赛等 | 100% |
| 2305 | 排序 | 2022 国赛/模拟赛等 | 100% |
| 2306 | 移动 | 2022 国赛/模拟赛等 | 100% |
| 2376 | 练习 | 2022 省赛 | 100% |
| 2379 | 英文字母 | 2022 省赛 | 100% |
| 2380 | 考勤刷卡 | 2022 省赛 | 100% |
| 2381 | 三角回文数 | 2022 省赛 | 100% |
| 2382 | 超级质数 | 2022 省赛 | 100% |
| 2385 | 最大和 | 2022 省赛 | 100% |
| 2386 | 染色时间 | 2022 省赛 | 100% |
| 2387 | k倍区间 | 2022 省赛 | 100% |
| 2388 | 第几小 | 2022 省赛 | 100% |
| 2390 | 单峰序列 | 2022 省赛 | 100% |
| 2410 | 最大连通 | 2022 国赛/模拟赛等 | 100% |
| 2411 | 星期几 | 2022 国赛/模拟赛等 | 100% |
| 2417 | 判断蓝桥 | 2022 国赛/模拟赛等 | 100% |
| 2479 | 方阵 | 2022 国赛/模拟赛等 | 100% |
| 2480 | 最长上升子序列 | 2022 国赛/模拟赛等 | 100% |
| 2482 | 时长计算 | 2022 国赛/模拟赛等 | 100% |
| 2483 | 数值判断 | 2022 国赛/模拟赛等 | 100% |
| 2484 | 第P页 | 2022 国赛/模拟赛等 | 100% |
| 2486 | 生成树 | 2022 国赛/模拟赛等 | 100% |
| 2487 | 平方和拆分 | 2022 国赛/模拟赛等 | 100% |
| 2488 | 最小公倍数 | 2022 国赛/模拟赛等 | 100% |
| 4124 | 分糖果2023 | 2022 国赛/模拟赛等 | 100% |