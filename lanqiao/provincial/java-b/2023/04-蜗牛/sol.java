// 蓝桥杯 2023 省赛 Java B 组 · D · 蜗牛
// dp[i][0] = 到第 i 根竹竿底部的最近时间；dp[i][1] = 到第 i 根竹竿传送出口高度 b_i 的最近时间。
// 竹竿上爬：向上 1/0.7 秒每单位，向下 1/1.3 秒每单位；x 轴上 1 秒每单位；传送 0 秒。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken();
        int n = (int) in.nval;
        double[] x = new double[n + 1];
        for (int i = 1; i <= n; ++i) { in.nextToken(); x[i] = in.nval; }
        double[] a = new double[n + 1], b = new double[n + 1];   // a_i：第 i 根的入口高度；b_i：出口高度
        for (int i = 1; i < n; ++i) {
            in.nextToken(); a[i] = in.nval;
            in.nextToken(); b[i + 1] = in.nval;
        }
        final double UP = 1.0 / 0.7, DOWN = 1.0 / 1.3;
        double[] dp0 = new double[n + 1], dp1 = new double[n + 1];
        final double INF = 1e18;
        for (int i = 1; i <= n; ++i) { dp0[i] = INF; dp1[i] = INF; }
        dp0[1] = x[1];
        dp1[1] = x[1] + a[1] * UP;
        for (int i = 1; i < n; ++i) {
            // 走到下一根底部
            dp0[i + 1] = Math.min(dp0[i + 1], dp0[i] + (x[i + 1] - x[i]));
            dp0[i + 1] = Math.min(dp0[i + 1], dp1[i] + b[i] * DOWN + (x[i + 1] - x[i]));
            // 传送到下一根的出口高度 b[i+1]
            double t = Math.min(dp0[i] + a[i] * UP, dp1[i] + Math.max(0, a[i] - b[i]) * (a[i] > b[i] ? UP : DOWN));
            dp1[i + 1] = Math.min(dp1[i + 1], t);
        }
        double ans = Math.min(dp0[n], dp1[n] + b[n] * DOWN);
        System.out.printf("%.2f%n", ans);
    }
}
