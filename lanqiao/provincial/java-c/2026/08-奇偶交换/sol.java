// 蓝桥杯 2026 省赛 Java C 组 · H · 奇偶交换
// 算法：相邻交换只能发生在奇偶之间，奇数内部的相对顺序、偶数内部的相对顺序都不变，故答案 =
//       C(N, 奇数个数) mod 998244353；复杂度 O(N)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.io.InputStream;

public class sol {
    static final long MOD = 998244353L;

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

    static long powMod(long b, long e) {
        long r = 1;
        b %= MOD;
        while (e > 0) {
            if ((e & 1) == 1) r = r * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        return r;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(new BufferedInputStream(System.in));
        int n = fs.nextInt();
        int odd = 0;
        for (int i = 0; i < n; ++i) {
            if ((fs.nextInt() & 1) == 1) ++odd;
        }

        long[] fac = new long[n + 1];
        long[] ifac = new long[n + 1];
        fac[0] = 1;
        for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i % MOD;
        ifac[n] = powMod(fac[n], MOD - 2);
        for (int i = n; i > 0; --i) ifac[i - 1] = ifac[i] * i % MOD;

        long ans = fac[n] * ifac[odd] % MOD * ifac[n - odd] % MOD;
        System.out.println(ans);
    }
}
