# 蓝桥 OJ 实测索引

本仓库的蓝桥题解不是「本地过样例就收工」——逐题提交到蓝桥云课 OJ，用平台的真实评测结果核对正确性，结果如实记在这里，包括没过的那部分。

## 汇总

- 实测 **42** 题，落在 **46** 个题目目录（同一道题在不同组别各存一份）
- **26** 题 100% 通过，`sol.cpp` 即该次 AC 的代码
- **16** 题未满分，逐题写明得分与卡点，不粉饰、不硬凑
- 平台判题数据 **53** 组，落在 **45** 个目录的 `samples/judge*.in|out`（排练一题平台报错，拿不到数据）
- 官方样例另存 `samples/official*.in|out`，共 **728** 组，两边互不覆盖

| 题目 | 题号 | 位置 | OJ 实测 | 提交 id |
| --- | --- | --- | --- | --- |
| 平面分割 | 596 | lanqiao/provincial/cpp-a/2020-2/01-平面分割 | **100%** | — |
| 游园安排 | 1024 | lanqiao/national/cpp-b/2020/06-游园安排 | **100%** | — |
| 质数行者 | 1027 | lanqiao/national/cpp-b/2020/09-质数行者 | **100%** | — |
| 奇偶覆盖 | 1040 | lanqiao/national/cpp-a/2020/07-奇偶覆盖 | 待攻克（0%） | — |
| 蓝跳跳 | 1048 | lanqiao/national/cpp-a/2020/08-蓝跳跳 | **100%** | — |
| 回路计数 | 1462 | lanqiao/provincial/cpp-a/2021/05-回路计数 | **100%** | — |
| 冰山 | 1560 | lanqiao/national/cpp-a/2021/07-冰山 | 待攻克（10%） | — |
| 灭鼠先锋 | 2061 | lanqiao/provincial/cpp-a/2022/02-灭鼠先锋 | **100%** | — |
| owo | 2176 | lanqiao/national/cpp-a/2022/05-owo | **100%** | — |
| 环境治理 | 2178 | lanqiao/national/cpp-a/2022/06-环境治理 | **100%** | — |
| 三角序列 | 2182 | lanqiao/national/cpp-a/2022/09-三角序列 | 待攻克（90%） | — |
| 最大数字 | 2193 | lanqiao/national/cpp-b/2022/04-最大数字 | 待攻克（90%） | — |
| 齿轮 | 2200 | lanqiao/national/cpp-b/2022/09-齿轮 | 待攻克（95%） | — |
| 小蓝做实验 | 2205 | lanqiao/national/cpp-c/2022/02-小蓝做实验 | 待攻克（0%） | — |
| 工作时长 | 3494 | lanqiao/provincial/cpp-c/2023/02-工作时长 | **100%** | — |
| 树上的路径 | 17102 | lanqiao/national/cpp-a/2023/09-树上的路径 | **100%** | — |
| 删边问题 | 17108 | lanqiao/national/cpp-b/2023/06-删边问题 | **100%** | — |
| 拼数字 | 17111 | lanqiao/national/cpp-b/2023/09-拼数字 | **100%** | — |
| 逃跑 | 17112 | lanqiao/national/cpp-b/2023/10-逃跑 | **100%** | — |
| 2023 | 17116 | lanqiao/national/cpp-c/2023/05-2023 | **100%** | — |
| 混乘数字 | 17121 | lanqiao/national/grad/2023/01-混乘数字 | **100%** | — |
| 彩色二叉树 | 17124 | lanqiao/national/grad/2023/06-彩色二叉树 | 待攻克（10%） | — |
| 最大算式 | 17130 | lanqiao/national/grad/2023/12-最大算式 | **100%** | — |
| 最长同类子串 | 17141 | lanqiao/national/grad/2023/14-最长同类子串 | **100%** | — |
| 斗蛐蛐 | 20115 | lanqiao/national/grad/2024/09-斗蛐蛐 | 待攻克（10%） | — |
| 儿童节快乐 | 20116 | lanqiao/national/cpp-a/2024/02-儿童节快乐 | 待攻克（0%） | — |
| 基因组合 | 20125 | lanqiao/national/cpp-c/2024/09-基因组合 | **100%** | — |
| 集合的数量 | 20127 | lanqiao/national/cpp-c/2024/05-集合的数量<br>lanqiao/national/grad/2024/12-集合的数量 | 待攻克（80%） | — |
| 进制判断 | 20130 | lanqiao/national/cpp-c/2024/04-进制判断 | **100%** | — |
| 排练 | 20135 | lanqiao/national/grad/2024/08-排练 | 待攻克（0%） | — |
| 设置密码 | 20140 | lanqiao/national/grad/2024/03-设置密码 | **100%** | — |
| 数学题 | 20146 | lanqiao/national/cpp-a/2024/10-数学题 | 待攻克（85%） | — |
| 特别的数组 | 20149 | lanqiao/national/cpp-c/2024/07-特别的数组<br>lanqiao/national/grad/2024/13-特别的数组 | 待攻克（30%） | — |
| 六一儿童节 | 20174 | lanqiao/national/cpp-c/2024/02-六一儿童节 | **100%** | — |
| 数字配对 | 21211 | lanqiao/national/cpp-c/2025/05-数字配对<br>lanqiao/national/grad/2025/04-数字配对 | **100%** | — |
| 上升序列构造 | 21220 | lanqiao/national/grad/2025/13-上升序列构造 | 待攻克（35%） | — |
| 宗门大比 | 21221 | lanqiao/national/cpp-c/2025/06-宗门大比<br>lanqiao/national/grad/2025/05-宗门大比 | **100%** | — |
| 公路 | 21225 | lanqiao/national/cpp-a/2025/10-公路 | **100%** | — |
| 生日相遇问题 | 21231 | lanqiao/national/cpp-a/2025/04-生日相遇问题 | **100%** | — |
| 翻倍 | 21257 | lanqiao/national/cpp-b/2025/07-翻倍 | **100%** | — |
| 不互质游戏 | 21777 | lanqiao/national/cpp-a/2026/10-不互质游戏 | 待攻克（50%） | — |
| 圆形灯环 | 21836 | lanqiao/national/cpp-a/2026/02-圆形灯环 | 待攻克（0%） | — |

## 怎么复跑

1. 进题目目录，`g++ -O2 -std=c++17 sol.cpp -o sol`（Java / Python 版本对应 `sol.java`、`sol.py`）
2. 用 `samples/judgeN.in` 喂进去，和 `judgeN.out` 对比
3. 想复核平台结果，拿表里的提交 id 去蓝桥云课的提交详情页对照

## 几条实测经验

- 判题数据只对**未通过**的提交开放下载，一次一组，所以已 AC 的题目目录里没有 `judgeN.*`，只有官方样例 `officialN.*`
- 提交前必须先打开题目页，否则接口返回「未找到用户挑战记录」
- 题解区的公开代码不是满分保证：42 题里有 10 题把题解区所有候选都试过仍未满分，6 题的题解区根本没有代码
- 平台 100% 也不等于算法在最坏范围站得住：拼数字（17111）判题 100%，但题面最大范围 $N,M\le10^6$ 的满分解法仍未定位，
  这一条照样在题目 README 里标 ⚠️
- 排练（20135）是平台判题端报错（`code 10102`），所有提交都拿不到评测结果，与代码无关

## 未通过的题目

保留原有实现，README 的「OJ 实测」一节写明得分、试过什么、卡在哪。拿不到满分就写拿不到，不把 90% 当通过。
