// 蓝桥杯 2026 省赛 Java A 组 · G · 魔法骰子
// 算法：E[L] = Σ_{k=1..n} P(L ≥ k) = Σ (1 - P(无 k 连 6))；对每个 k 用前缀 DP 求 P(无 k 连 6)，
//       转移用滚动和把每次 O(k) 降到 O(1)；总复杂度 O(n^2)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        double[] p = new double[6];
        for (int i = 0; i < 6; ++i) p[i] = fs.nextDouble();
        double p6 = p[5], q = 1.0 - p6;

        double ans = 0;
        double[] f = new double[n + 1];
        for (int k = 1; k <= n; ++k) {
            // f[i] = P(前 i 次中不含 k 个连续 6)
            f[0] = 1.0;
            double S = 1.0;          // S_i = Σ_{t=0}^{min(k-1,i-1)} p6^t * f[i-1-t]
            double p6i = 1.0;        // p6^i
            double p6k = Math.pow(p6, k);
            for (int i = 1; i <= n; ++i) {
                p6i *= p6;
                f[i] = q * S + (i <= k - 1 ? p6i : 0.0);
                // S_{i+1} = f[i] + p6*S_i - (i >= k ? p6^k * f[i-k] : 0)
                S = f[i] + p6 * S - (i >= k ? p6k * f[i - k] : 0.0);
            }
            ans += 1.0 - f[n];
        }
        System.out.printf("%.2f%n", ans);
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
        double nextDouble() { return Double.parseDouble(nextToken()); }
        String nextToken() {
            int c = read();
            while (c != -1 && (c <= ' ' || c > '~')) c = read();
            StringBuilder sb = new StringBuilder();
            while (c > ' ' && c <= '~') { sb.append((char) c); c = read(); }
            return sb.toString();
        }
    }
}
