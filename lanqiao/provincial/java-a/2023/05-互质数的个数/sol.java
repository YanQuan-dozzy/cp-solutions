// 蓝桥杯 2023 省赛 Java A 组 · E · 互质数的个数
// 算法：答案即 φ(a^b) = ∏ p^(e·b-1)(p-1)；指数用费马小定理对 MOD-1 取模，p == MOD 时单独处理；复杂度 O(√a + log b)
// 提交蓝桥杯时把类名改成 Main
// 与 lanqiao/provincial/cpp-c/2023/07-互质数的个数 同题，算法一致
import java.io.BufferedInputStream;
import java.io.IOException;
import java.math.BigInteger;

public class sol {

    static final long MOD = 998244353L;

    static long powMod(long b, long e) {
        long r = 1 % MOD;
        b %= MOD;
        while (e > 0) {
            if ((e & 1) == 1) r = r * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        return r;
    }

    /** 单个质因子 p 的指数 e（a 中），a^b 中该因子指数为 e*b，φ 中贡献 p^(e*b-1)*(p-1) */
    static long factorTerm(long p, int e, long b) {
        BigInteger expo = BigInteger.valueOf(e).multiply(BigInteger.valueOf(b)).subtract(BigInteger.ONE);
        if (p == MOD) return expo.signum() == 0 ? MOD - 1 : 0;   // p ≡ 0 (mod MOD)，指数 ≥ 1 时整项为 0
        long ex = expo.mod(BigInteger.valueOf(MOD - 1)).longValue();
        return powMod(p % MOD, ex) * ((p - 1) % MOD) % MOD;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        long a = fs.nextLong(), b = fs.nextLong();
        long ans = 1, x = a;
        for (long p = 2; p * p <= x; p++) {
            if (x % p != 0) continue;
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            ans = ans * factorTerm(p, e, b) % MOD;
        }
        if (x > 1) ans = ans * factorTerm(x, 1, b) % MOD;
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
