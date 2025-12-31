// 蓝桥杯 2022 省赛 Java B 组 · I · 红绿灯
// 算法：把 M 个灯切成 M+1 段路，dp[i][c] = 到达第 i 个节点（已等到绿灯）的最早时刻，c 为距上次用氮气已过的灯数；复杂度 O(MK)
// 提交蓝桥杯时把类名改成 Main
import java.io.InputStream;
import java.io.IOException;

public class sol {
    static final long INF = Long.MAX_VALUE / 4;

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        long N = fs.nextInt();
        int M = fs.nextInt();
        int K = fs.nextInt();
        long V = fs.nextInt();

        long[] A = new long[M + 2], B = new long[M + 2], C = new long[M + 2];
        for (int i = 1; i <= M; i++) {
            A[i] = fs.nextInt();
            B[i] = fs.nextInt();
            C[i] = fs.nextInt();
        }

        // 节点 0 = 家，1..M = 红绿灯，M+1 = 公司；d[i] 是节点 i 到 i+1 的距离
        long[] d = new long[M + 1];
        long prev = 0;
        for (int i = 1; i <= M; i++) {
            d[i - 1] = A[i] - prev;
            prev = A[i];
        }
        d[M] = N - prev;

        long[][] dp = new long[M + 2][K + 1];
        for (long[] row : dp) java.util.Arrays.fill(row, INF);
        dp[0][K] = 0;                       // 初始时氮气可用（记作已过 K 个灯）

        for (int i = 0; i <= M; i++) {
            for (int c = 0; c <= K; c++) {
                long t = dp[i][c];
                if (t == INF) continue;
                // 1) 正常行驶
                long t1 = t + d[i] * V;
                if (i + 1 <= M) t1 = waitGreen(i + 1, t1, B, C);
                relax(dp[i + 1], Math.min(K, c + 1), t1);
                // 2) 用氮气瞬移（冷却完毕才可用），过灯后冷却计数从 1 起
                if (c == K) {
                    long t2 = t;
                    if (i + 1 <= M) t2 = waitGreen(i + 1, t2, B, C);
                    relax(dp[i + 1], Math.min(K, 1), t2);
                }
            }
        }

        long ans = INF;
        for (int c = 0; c <= K; c++) ans = Math.min(ans, dp[M + 1][c]);
        System.out.println(ans);
    }

    static void relax(long[] row, int c, long t) {
        if (t < row[c]) row[c] = t;
    }

    // 在第 j 个灯处，t 时刻到达；绿灯区间是每周期 [0, B)，正好赶上由绿变红也要等
    static long waitGreen(int j, long t, long[] B, long[] C) {
        long T = B[j] + C[j];
        long r = t % T;
        return r < B[j] ? t : t + (T - r);
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int ptr = 0, len = 0;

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
            int c, r = 0;
            do { c = read(); } while (c != -1 && (c < '0' || c > '9'));
            while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = read(); }
            return r;
        }
    }
}
