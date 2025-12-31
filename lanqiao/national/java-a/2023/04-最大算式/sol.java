// 蓝桥杯 2023 国赛 Java A 组 · D · 最大算式
// 组别：Java A 组
// 洛谷 P12234  https://www.luogu.com.cn/problem/P12234
// 提交蓝桥杯时把类名改成 Main
//
// 思路（切段求积）：
//  ① 任何由 + * 和括号组成的算式，其值 ≤ "把序列切成若干连续段、每段求和、再把各段和相乘" 的最大值：
//     对表达式树归纳 —— 遇到 ×：两子式的段划分拼起来，乘积不变小；遇到 +：两子式的值之和 ≤ 两段总和 ≤ 单段总和。
//     反过来任何切分都能用括号实现，所以答案 = max_{切分} ∏ 段和。
//  ② 段和都是整数，两段和 a,b ≥ 2 时 a·b ≥ a+b，所以"能切就切"；
//     值为 1 的段切出来只会让乘积变小（1 乘任何数都不变），必须并进相邻段，值为 0 的段等价于并进相邻段（不改变段和）。
//  ③ 于是每个"大数"(≥2) 自成一段，最多再吸收左右各 1 个 1（超过 1 个不如让它们自成一段）；
//     而连续的 1 自成若干段时就是整数拆分，段和尽量取 3（余 1 时改 3+1 为 2+2）。
//  ④ 由于同一段 1 的两个 1 只会影响相邻两个大数，用只有 2 个状态的链式 DP（贴左 / 贴右）即可；
//     DP 比较用对数（因子都 ≤ 1e9+2，n ≤ 1e5，最小相对差 ~1e-9 远大于 double 的累积误差）。
// 复杂度：O(n)。
import java.io.*;
import java.util.*;

public class sol {
    static final long MOD = 1000000007L;
    static final double LN2 = Math.log(2), LN3 = Math.log(3);

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        int[] a = new int[n];
        String[] parts = br.readLine().trim().split("\\s+");
        for (int i = 0; i < n; i++) a[i] = Integer.parseInt(parts[i]);

        long ans = 1;
        for (long f : factors(a)) ans = ans * (f % MOD) % MOD;
        System.out.println(ans % MOD);
    }

    /** 返回最优切分下每一段的段和 */
    static List<Long> factors(int[] a) {
        List<Long> res = new ArrayList<>();
        List<Integer> v = new ArrayList<>();          // 去掉 0：0 并进任何一段都不改变段和
        for (int x : a) if (x != 0) v.add(x);
        if (v.isEmpty()) { res.add(0L); return res; }  // 全是 0

        List<Long> big = new ArrayList<>();            // 大数（≥2）
        List<Integer> runs = new ArrayList<>();        // runs[0]：第一个大数之前的 1 的个数；runs[i]：第 i、i+1 个大数之间
        int ones = 0;
        for (int x : v) {
            if (x == 1) ones++;
            else { big.add((long) x); runs.add(ones); ones = 0; }
        }
        runs.add(ones);                                // 末尾 1 段

        int m = big.size();
        if (m == 0) {                                  // 全是 1：整数拆分
            int L = runs.get(0);
            if (L == 1) res.add(1L); else pushBreak(res, L);
            return res;
        }

        final double NEG = Double.NEGATIVE_INFINITY;
        double[] dp = new double[2];                   // dp[t]：1 段里 t 个 1 贴给下一个大数时的最优值（对数）
        dp[0] = dp[1] = NEG;
        int s0 = runs.get(0);
        for (int aL = 0; aL <= 1; aL++) {
            int mid = s0 - aL;
            if (mid == 0 || mid >= 2) dp[aL] = logBreak(mid);
        }

        int[][] bestPrev = new int[Math.max(1, m)][2];
        int[][] bestAL = new int[Math.max(1, m)][2];
        for (int i = 1; i < m; i++) {
            double[] nd = {NEG, NEG};
            int s = runs.get(i);
            for (int aR = 0; aR <= 1; aR++)
                for (int aL = 0; aL <= 1; aL++) {
                    int mid = s - aL - aR;
                    if (mid != 0 && mid < 2) continue;          // 剩下 1 个 1 无处安放
                    for (int t = 0; t <= 1; t++) {
                        if (dp[t] == NEG) continue;
                        double cand = dp[t] + Math.log(big.get(i - 1) + t + aL) + logBreak(mid);
                        if (cand > nd[aR]) { nd[aR] = cand; bestPrev[i][aR] = t; bestAL[i][aR] = aL; }
                    }
                }
            dp = nd;
        }

        int sl = runs.get(m);
        double bestLog = NEG;
        int bestT = -1, bestALf = -1;
        for (int aL = 0; aL <= 1; aL++) {
            int mid = sl - aL;
            if (mid != 0 && mid < 2) continue;
            for (int t = 0; t <= 1; t++) {
                if (dp[t] == NEG) continue;
                double cand = dp[t] + Math.log(big.get(m - 1) + t + aL) + logBreak(mid);
                if (cand > bestLog) { bestLog = cand; bestT = t; bestALf = aL; }
            }
        }

        // 回溯出每一段的段和
        pushBreak(res, sl - bestALf);
        res.add(big.get(m - 1) + bestT + bestALf);
        int t = bestT;
        for (int i = m - 1; i >= 1; i--) {
            int aR = t, aL = bestAL[i][aR];
            pushBreak(res, runs.get(i) - aL - aR);
            res.add(big.get(i - 1) + bestPrev[i][aR] + aL);
            t = bestPrev[i][aR];
        }
        pushBreak(res, runs.get(0) - t);
        return res;
    }

    /** 整数拆分：m 个 1 自成若干段，段和尽量取 3（余 1 时用 2+2） */
    static void pushBreak(List<Long> res, int m) {
        if (m == 0) return;
        if (m == 1) { res.add(1L); return; }
        int e3, e2;
        if (m % 3 == 0) { e3 = m / 3; e2 = 0; }
        else if (m % 3 == 1) { e3 = (m - 4) / 3; e2 = 2; }
        else { e3 = (m - 2) / 3; e2 = 1; }
        for (int i = 0; i < e3; i++) res.add(3L);
        for (int i = 0; i < e2; i++) res.add(2L);
    }

    static double logBreak(int m) {
        if (m < 2) return 0;
        int e3, e2;
        if (m % 3 == 0) { e3 = m / 3; e2 = 0; }
        else if (m % 3 == 1) { e3 = (m - 4) / 3; e2 = 2; }
        else { e3 = (m - 2) / 3; e2 = 1; }
        return e3 * LN3 + e2 * LN2;
    }
}
