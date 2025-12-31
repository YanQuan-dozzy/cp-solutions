// 蓝桥杯 2026 省赛 Java C 组 · G · 智能产线排程优化
// 算法：按交付期限升序（EDD）依次决策每份订单「给 A / 给 B / 放弃」，dp[t1][t2] 表示两条线累计
//       加工时间为 t1、t2 时的最大收益（两线都按 EDD 顺序加工即最优）；复杂度 O(N·D²)，D = max d ≤ 1000
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.Arrays;

public class sol {
    static final class FastScanner {
        private final InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int len, ptr;

        FastScanner(InputStream is) { in = is; }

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
            while (c <= ' ' && c != -1) c = read();
            int x = 0;
            while (c > ' ') {
                x = x * 10 + (c - '0');
                c = read();
            }
            return x;
        }
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(new BufferedInputStream(System.in));
        int n = fs.nextInt();
        int[][] job = new int[n][3];              // {d, p, r}
        int maxD = 0;
        for (int i = 0; i < n; ++i) {
            int p = fs.nextInt(), d = fs.nextInt(), r = fs.nextInt();
            job[i][0] = d;
            job[i][1] = p;
            job[i][2] = r;
            if (d > maxD) maxD = d;
        }
        Arrays.sort(job, (x, y) -> Integer.compare(x[0], y[0]));   // 按期限升序

        final int w = maxD + 1;
        final int[] dp = new int[w * w];                            // dp[t1 * w + t2]
        Arrays.fill(dp, -1);
        dp[0] = 0;

        long pref = 0;                                              // 已处理订单的总加工时间
        for (int[] jb : job) {
            int d = jb[0], p = jb[1], r = jb[2];
            int hi = (int) Math.min(maxD, pref);                    // 两线累计时间不会超过 pref
            for (int t1 = hi; t1 >= 0; --t1) {                      // 倒序保证每份订单只用一次
                int base = t1 * w;
                boolean putA = t1 + p <= d;
                int rowA = (t1 + p) * w;
                for (int t2 = hi; t2 >= 0; --t2) {
                    int cur = dp[base + t2];
                    if (cur < 0) continue;
                    int nv = cur + r;
                    if (putA && nv > dp[rowA + t2]) dp[rowA + t2] = nv;
                    if (t2 + p <= d && nv > dp[base + t2 + p]) dp[base + t2 + p] = nv;
                }
            }
            pref += p;
        }

        int ans = 0;
        for (int v : dp) if (v > ans) ans = v;
        System.out.println(ans);
    }
}
