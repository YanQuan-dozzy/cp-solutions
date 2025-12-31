// 蓝桥杯 2025 省赛 Java A 组 · G · 甘蔗
// 算法：dp[h] = 上一根最终高 h 时「未砍」的最多个数，按 |h2−h| ∈ B 转移；复杂度 O(n·maxA·|B|)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt(), m = fs.nextInt();
        int[] a = new int[n];
        int maxA = 0;
        for (int i = 0; i < n; ++i) {
            a[i] = fs.nextInt();
            if (a[i] > maxA) maxA = a[i];
        }
        int[] tmp = new int[m];
        for (int i = 0; i < m; ++i) tmp[i] = fs.nextInt();
        Arrays.sort(tmp);
        int k = 0;
        int[] b = new int[m];
        for (int i = 0; i < m; ++i) {
            if (i == 0 || tmp[i] != tmp[i - 1]) b[k++] = tmp[i];
        }

        final int NEG = -1000000;
        int[] dp = new int[maxA + 1];
        int[] ndp = new int[maxA + 1];
        Arrays.fill(dp, NEG);
        for (int h = 0; h <= a[0]; ++h) dp[h] = (h == a[0]) ? 1 : 0;   // 第一根可砍到任意更小值

        for (int i = 1; i < n; ++i) {
            Arrays.fill(ndp, NEG);
            for (int h = 0; h <= maxA; ++h) {
                int cur = dp[h];
                if (cur == NEG) continue;
                for (int j = 0; j < k; ++j) {
                    int d = b[j];
                    int h1 = h - d;
                    if (h1 >= 0 && h1 <= a[i]) {
                        int cand = cur + (h1 == a[i] ? 1 : 0);
                        if (cand > ndp[h1]) ndp[h1] = cand;
                    }
                    if (d != 0) {
                        int h2 = h + d;
                        if (h2 >= 0 && h2 <= a[i]) {
                            int cand = cur + (h2 == a[i] ? 1 : 0);
                            if (cand > ndp[h2]) ndp[h2] = cand;
                        }
                    }
                }
            }
            int[] sw = dp; dp = ndp; ndp = sw;
        }

        int best = NEG;
        for (int h = 0; h <= a[n - 1]; ++h) if (dp[h] > best) best = dp[h];
        System.out.println(best <= NEG ? -1 : n - best);
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int len = 0, ptr = 0;
        FastScanner(InputStream in) { this.in = in; }
        private int read() {
            if (ptr >= len) {
                try { len = in.read(buf); ptr = 0; } catch (Exception e) { len = -1; }
                if (len <= 0) return -1;
            }
            return buf[ptr++];
        }
        int nextInt() {
            int c, sgn = 1, r = 0;
            do { c = read(); } while (c != -1 && (c < '0' || c > '9') && c != '-');
            if (c == '-') { sgn = -1; c = read(); }
            while (c >= '0' && c <= '9') { r = r * 10 + c - '0'; c = read(); }
            return r * sgn;
        }
    }
}
