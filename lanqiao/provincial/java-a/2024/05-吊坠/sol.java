// 蓝桥杯 2024 省赛 Java A 组 · E · 吊坠
// 与 2024 省赛研究生组 D 题同题：两两求环形最长公共子串（双串各复制一倍后 O(m^2) DP），
// 再做最大生成树（Prim）。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String[] first = br.readLine().trim().split("\\s+");
        int n = Integer.parseInt(first[0]), m = Integer.parseInt(first[1]);
        String[] s = new String[n];
        for (int i = 0; i < n; ++i) {
            String t = br.readLine().trim();
            s[i] = t + t;
        }
        int[][] w = new int[n][n];
        int len = 2 * m;
        int[] dp = new int[len + 1], ndp = new int[len + 1];
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                java.util.Arrays.fill(dp, 0);
                int best = 0;
                for (int a = 1; a <= len; ++a) {
                    ndp[0] = 0;
                    char ca = s[i].charAt(a - 1);
                    for (int b = 1; b <= len; ++b) {
                        if (ca == s[j].charAt(b - 1)) {
                            ndp[b] = Math.min(dp[b - 1] + 1, m);
                            if (ndp[b] > best) best = ndp[b];
                        } else {
                            ndp[b] = 0;
                        }
                    }
                    int[] tmp = dp; dp = ndp; ndp = tmp;
                }
                w[i][j] = w[j][i] = best;
            }
        }
        boolean[] used = new boolean[n];
        int[] best = new int[n];
        int ans = 0;
        for (int it = 0; it < n; ++it) {
            int v = -1;
            for (int i = 0; i < n; ++i)
                if (!used[i] && (v < 0 || best[i] > best[v])) v = i;
            used[v] = true;
            if (it > 0) ans += best[v];
            for (int i = 0; i < n; ++i)
                if (!used[i] && w[v][i] > best[i]) best[i] = w[v][i];
        }
        System.out.println(ans);
    }
}
