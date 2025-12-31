// 蓝桥杯 2023 省赛 Java B 组 · G · 合并石子
// 区间 DP：dp[l][r][c] = 把 [l,r] 合并成一堆且颜色为 c 的最小花费。
// 合并两堆同色 c 得到颜色 (c+1)%3，花费为两段石子总数。
// 再对前缀做「堆数最少、其次花费最小」的字典序 DP 得到答案。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken();
        int n = (int) in.nval;
        int[] cnt = new int[n + 1], col = new int[n + 1];
        long[] pre = new long[n + 1];
        for (int i = 1; i <= n; ++i) { in.nextToken(); cnt[i] = (int) in.nval; pre[i] = pre[i - 1] + cnt[i]; }
        for (int i = 1; i <= n; ++i) { in.nextToken(); col[i] = (int) in.nval; }

        final long INF = Long.MAX_VALUE / 4;
        long[][][] dp = new long[n + 1][n + 1][3];
        for (int i = 1; i <= n; ++i)
            for (int j = 0; j < 3; ++j) dp[i][i][j] = INF;
        for (int i = 1; i <= n; ++i) dp[i][i][col[i]] = 0;

        for (int len = 2; len <= n; ++len) {
            for (int l = 1; l + len - 1 <= n; ++l) {
                int r = l + len - 1;
                for (int j = 0; j < 3; ++j) dp[l][r][j] = INF;
                long add = pre[r] - pre[l - 1];
                for (int m = l; m < r; ++m) {
                    for (int c = 0; c < 3; ++c) {
                        if (dp[l][m][c] >= INF || dp[m + 1][r][c] >= INF) continue;
                        int nc = (c + 1) % 3;
                        long v = dp[l][m][c] + dp[m + 1][r][c] + add;
                        if (v < dp[l][r][nc]) dp[l][r][nc] = v;
                    }
                }
            }
        }

        // 前缀字典序 DP：fCnt[i] 最少堆数，fCost[i] 对应最小花费
        int[] fCnt = new int[n + 1];
        long[] fCost = new long[n + 1];
        fCnt[0] = 0; fCost[0] = 0;
        for (int i = 1; i <= n; ++i) {
            fCnt[i] = Integer.MAX_VALUE;
            fCost[i] = INF;
            for (int j = 1; j <= i; ++j) {
                long best = INF;
                for (int c = 0; c < 3; ++c) best = Math.min(best, dp[j][i][c]);
                if (best >= INF) continue;
                int nc = fCnt[j - 1] + 1;
                long nv = fCost[j - 1] + best;
                if (nc < fCnt[i] || (nc == fCnt[i] && nv < fCost[i])) {
                    fCnt[i] = nc;
                    fCost[i] = nv;
                }
            }
        }
        System.out.println(fCnt[n] + " " + fCost[n]);
    }
}
