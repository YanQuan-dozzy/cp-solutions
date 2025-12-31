// 蓝桥杯 2023 国赛 Java B 组 · E · 星球
// 洛谷 P12220  https://www.luogu.com.cn/problem/P12220
// 思路：带权旅行商问题。dp[mask][i] 表示已访问集合为 mask、当前停在星球 i 时的最小能量。
// 转移：再去未访问的星球 j，代价为 dist(i,j) * w[j]；起点任选（起点防御值不计入）。
// 复杂度 O(2^n n^2)，n ≤ 18；距离用 double，答案保留两位小数。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        int[] x = new int[n], y = new int[n], z = new int[n], w = new int[n];
        for (int i = 0; i < n; i++) {
            StringTokenizer st = new StringTokenizer(br.readLine());
            x[i] = Integer.parseInt(st.nextToken());
            y[i] = Integer.parseInt(st.nextToken());
            z[i] = Integer.parseInt(st.nextToken());
            w[i] = Integer.parseInt(st.nextToken());
        }

        // cost[i][j]：从 i 进攻 j 的能量 = 直线距离 × j 的防御值
        double[][] cost = new double[n][n];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                double dx = x[i] - x[j], dy = y[i] - y[j], dz = z[i] - z[j];
                cost[i][j] = Math.sqrt(dx * dx + dy * dy + dz * dz) * w[j];
            }
        }

        int full = (1 << n) - 1;
        double[][] dp = new double[1 << n][n];
        double INF = Double.MAX_VALUE / 4;
        for (double[] row : dp) Arrays.fill(row, INF);
        for (int i = 0; i < n; i++) dp[1 << i][i] = 0;

        for (int mask = 1; mask <= full; mask++) {
            for (int i = 0; i < n; i++) {
                if ((mask & (1 << i)) == 0 || dp[mask][i] == INF) continue;
                for (int j = 0; j < n; j++) {
                    if ((mask & (1 << j)) != 0) continue;
                    int nm = mask | (1 << j);
                    double v = dp[mask][i] + cost[i][j];
                    if (v < dp[nm][j]) dp[nm][j] = v;
                }
            }
        }

        double ans = INF;
        for (int i = 0; i < n; i++) ans = Math.min(ans, dp[full][i]);
        System.out.printf("%.2f%n", ans);
    }
}
