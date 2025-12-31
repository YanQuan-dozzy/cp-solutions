// 蓝桥杯 2024 国赛 Java C 组 · J · 羊圈
// 算法：期望可加，等价于「最大化被框住的 p_i 之和」。羊圈数量 n ≤ 15，用状压 DP：
//       dp[pos][mask] = 用掉 mask 里的羊圈、处理完前 pos 只羊时的最大覆盖概率和；
//       转移：空过一只羊，或用某个未用羊圈从 pos 框到 min(m, pos+l_j)。
//       概率按「分」放大成整数，避免浮点误差；复杂度 O(m · 2^n · n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.util.Arrays;

public class sol {

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt(), m = fs.nextInt();
        int[] l = new int[n];
        for (int i = 0; i < n; i++) l[i] = fs.nextInt();

        int[] p = new int[m];                    // 概率 ×100
        int[] pre = new int[m + 1];
        for (int i = 0; i < m; i++) {
            p[i] = (int) Math.round(Double.parseDouble(fs.next()) * 100);
            pre[i + 1] = pre[i] + p[i];
        }
        int total = pre[m];

        int masks = 1 << n;
        int[][] dp = new int[m + 1][masks];
        for (int[] row : dp) Arrays.fill(row, -1);
        dp[0][0] = 0;

        for (int pos = 0; pos < m; pos++)
            for (int mask = 0; mask < masks; mask++) {
                int cur = dp[pos][mask];
                if (cur < 0) continue;
                if (cur > dp[pos + 1][mask]) dp[pos + 1][mask] = cur;      // 这只羊不框
                for (int j = 0; j < n; j++) {
                    if ((mask >> j & 1) != 0) continue;
                    int end = Math.min(m, pos + l[j]);
                    int v = cur + pre[end] - pre[pos];
                    int nm = mask | (1 << j);
                    if (v > dp[end][nm]) dp[end][nm] = v;
                }
            }

        int best = 0;
        for (int mask = 0; mask < masks; mask++) best = Math.max(best, dp[m][mask]);
        int ans = total - best;
        System.out.println((ans / 100) + "." + (ans % 100 < 10 ? "0" : "") + (ans % 100));
    }

    static class FastScanner {
        private final BufferedInputStream in = new BufferedInputStream(System.in);
        private final byte[] buf = new byte[1 << 16];
        private int len = 0, ptr = 0;

        private int read() throws IOException {
            if (ptr >= len) {
                len = in.read(buf);
                ptr = 0;
                if (len <= 0) return -1;
            }
            return buf[ptr++];
        }

        int nextInt() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            int v = 0;
            while (c > ' ') { v = v * 10 + (c - '0'); c = read(); }
            return v;
        }

        String next() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            StringBuilder sb = new StringBuilder();
            while (c > ' ') { sb.append((char) c); c = read(); }
            return sb.toString();
        }
    }
}
