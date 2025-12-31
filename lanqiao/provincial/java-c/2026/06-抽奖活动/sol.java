// 蓝桥杯 2026 省赛 Java C 组 · F · 抽奖活动
// 算法：状压 DP，dp[mask] = 恰好取走 mask 这些小球时的最大数值和，按「当前剩余序列」判定
//       可取的球再转移；复杂度 O(2^n · n)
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
        int n = fs.nextInt(), k = fs.nextInt();
        int[] a = new int[n];
        for (int i = 0; i < n; ++i) a[i] = fs.nextInt();

        final int full = 1 << n;
        int[] pc = new int[full];
        for (int mask = 1; mask < full; ++mask) pc[mask] = pc[mask >> 1] + (mask & 1);

        int[] dp = new int[full];
        Arrays.fill(dp, -1);
        dp[0] = 0;
        int ans = 0;
        for (int mask = 0; mask < full; ++mask) {
            int cur = dp[mask];
            if (cur < 0) continue;
            int taken = pc[mask];
            if (taken <= k && cur > ans) ans = cur;
            if (taken == k) continue;                 // 次数已用完
            int len = n - taken;                      // 当前剩余小球个数
            for (int b = 0; b < n; ++b) {
                if (((mask >> b) & 1) != 0) continue;
                int leftGone = pc[mask & ((1 << b) - 1)]; // 该球左侧已被拿走的个数
                int i = b - leftGone + 1;                 // 在当前剩余序列中的排名
                int right = len - i;
                if (right <= 0) continue;             // 必须 R > 0
                if ((i - 1) % right != 0) continue;   // L 是 R 的整数倍
                int nm = mask | (1 << b);
                int nv = cur + a[b];
                if (nv > dp[nm]) dp[nm] = nv;
            }
        }
        System.out.println(ans);
    }
}
