// 蓝桥杯 2023 省赛 Java A 组 · I · 高塔
// 算法：设 P_k = ∏_{i≤k} A_i，用 k 回合耗完油的方案数为 P_k·C(m+k-1, 2k-1)，
//       打满 n 回合的方案数为 P_n·C(m+n, 2n)，两者相加；组合数用递推 O(1) 转移；复杂度 O(n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;

public class sol {

    static final long MOD = 998244353L;

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        long m = fs.nextLong();
        long[] a = new long[n];
        for (int i = 0; i < n; i++) a[i] = fs.nextLong() % MOD;

        int lim = Math.max(2, 2 * n);
        long[] inv = new long[lim + 1];
        inv[1] = 1;
        for (int i = 2; i <= lim; i++) inv[i] = (MOD - MOD / i) * inv[(int) (MOD % i)] % MOD;

        long mMod = m % MOD;
        long ans = 0, pref = 1;
        // H(k) = C(m+k-1, 2k-1)，H(1) = m
        long H = mMod;
        for (int k = 1; k <= n - 1; k++) {
            pref = pref * a[k - 1] % MOD;
            ans = (ans + pref * H) % MOD;
            if (k < n - 1) {   // 循环结束时 H 恰好停在 H(n-1)
                long mk = ((m + k) % MOD) * (((m - k) % MOD + MOD) % MOD) % MOD;
                H = H * mk % MOD * inv[2 * k] % MOD * inv[2 * k + 1] % MOD;
            }
        }
        // 最后一回合：C(m+n, 2n)
        long last;
        if (n == 1) {
            last = mMod * ((m + 1) % MOD) % MOD * inv[2] % MOD;      // C(m+1,2)
        } else {
            long t = ((m + n) % MOD) * ((m + n - 1) % MOD) % MOD * (((m - n + 1) % MOD + MOD) % MOD) % MOD;
            last = H * t % MOD * inv[2 * n] % MOD * inv[2 * n - 1] % MOD * inv[2 * n - 2] % MOD;
        }
        ans = (ans + pref * a[n - 1] % MOD * last) % MOD;

        StringBuilder sb = new StringBuilder();
        sb.append(ans).append('\n');
        System.out.print(sb);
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

        int nextInt() throws IOException { return (int) nextLong(); }

        long nextLong() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            int sgn = 1;
            if (c == '-') { sgn = -1; c = read(); }
            long v = 0;
            while (c > ' ') { v = v * 10 + (c - '0'); c = read(); }
            return v * sgn;
        }
    }
}
