// 蓝桥杯 2023 国赛 Java A 组 · G · 连续数组
// 组别：Java A 组
// 洛谷 P12236  https://www.luogu.com.cn/problem/P12236
// 提交蓝桥杯时把类名改成 Main
//
// 思路：N ≤ 15，是经典"排列 + 相邻关系约束"的状压 DP。
//      dp[mask][last] = 用掉集合 mask、最后一位是 last 的方案数。
//      设已放 len = popcount(mask) 个数，下一个位置是 len（0 基），
//      关系数组 rel[len-1] 为 1 时只能放 last+1，为 0 时不能放 last+1。
//      答案 = Σ_last dp[全集][last]。
// 复杂度：O(2^N · N^2)，2^15·15·15 ≈ 7e6。
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        int[] rel = new int[Math.max(1, n - 1)];
        if (n > 1) {
            String[] parts = br.readLine().trim().split("\\s+");
            for (int i = 0; i < n - 1; i++) rel[i] = Integer.parseInt(parts[i]);
        }
        if (n == 1) {                     // 只有一个数的排列恒为 1 种
            System.out.println(1);
            return;
        }

        int full = (1 << n) - 1;
        long[][] dp = new long[full + 1][n];
        for (int v = 0; v < n; v++) dp[1 << v][v] = 1;   // 第一位随便放
        for (int mask = 1; mask <= full; mask++) {
            int len = Integer.bitCount(mask);            // 已经放了 len 位
            if (len >= n) continue;
            int r = rel[len - 1];                        // 第 len-1 与第 len 位之间的关系
            for (int last = 0; last < n; last++) {
                long cur = dp[mask][last];
                if (cur == 0) continue;
                if (r == 1) {                            // 必须连续
                    int nxt = last + 1;
                    if (nxt < n && (mask >> nxt & 1) == 0) dp[mask | 1 << nxt][nxt] += cur;
                } else {                                 // 必须不连续
                    for (int nxt = 0; nxt < n; nxt++) {
                        if (nxt == last + 1) continue;
                        if ((mask >> nxt & 1) == 1) continue;
                        dp[mask | 1 << nxt][nxt] += cur;
                    }
                }
            }
        }
        long ans = 0;
        for (int v = 0; v < n; v++) ans += dp[full][v];
        System.out.println(ans);
    }
}
