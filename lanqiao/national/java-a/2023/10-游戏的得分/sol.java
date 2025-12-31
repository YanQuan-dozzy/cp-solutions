// 蓝桥杯 2023 国赛 Java A 组 · J · 游戏的得分
// 组别：Java A 组
// 洛谷 P12239  https://www.luogu.com.cn/problem/P12239
// 提交蓝桥杯时把类名改成 Main
//
// 思路：设一局里小蓝赢 w 次、小乔赢 l 次（w+l = r）。赢一次 ×4=2²，输一次 ×2=2¹，于是
//      小蓝分数 = 2^(2w+l)，小乔分数 = 2^(w+2l)。记 x = 2w+l、y = w+2l，
//      则 a ≡ 2^x、b ≡ 2^y (mod p)，且 w = (2x-y)/3、l = (2y-x)/3 ≥ 0，r = (x+y)/3。
//      于是问题变成：求离散对数 x ≡ A、y ≡ B (mod ord(2))，再在 x=A+i·N、y=B+j·N 里
//      找最小的 (x+y)/3（i+j 从小到大枚举即可，因为 r 随 i+j 单调增）。
//      p = 998244353，p-1 = 2^23·7·17 很光滑，但 2 只是二次剩余（ord(2) = (p-1)/2 = 2^22·7·17），
//      所以 a 不在 ⟨2⟩ 里（如 6）就直接输出 -1 —— 这正是样例 2 的情形。
//      离散对数用 Pohlig-Hellman：分成 2^22、7、17 三部分逐段求，再 CRT 合并。
// 复杂度：预处理 O(log p)，每次询问 O(log² p)。
import java.io.*;

public class sol {
    static final long P = 998244353L;

    static long N;          // ord(2)
    static int M2;          // N 中 2 的幂部分 2^a
    static int BITS;        // a
    static int REST;        // N / M2 （= 119）
    static long g2;         // 2^REST，阶为 M2
    static long[] negPow2;  // negPow2[k] = g2^{-2^k}
    static long[] restPow;  // restPow[j] = (2^M2)^j，j < REST
    static long invM2modRest;

    public static void main(String[] args) throws Exception {
        init();
        FastReader in = new FastReader();
        int T = in.nextInt();
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < T; i++) {
            long a = in.nextLong(), b = in.nextLong();
            sb.append(solve(a, b)).append('\n');
        }
        System.out.print(sb);
    }

    /** 预处理：求 ord(2)，准备 2 的幂部分与 119 部分的表 */
    static void init() {
        long ord = P - 1;
        for (long q : new long[]{2, 7, 17}) {
            while (ord % q == 0 && pow(2, ord / q) == 1) ord /= q;
        }
        N = ord;                                  // 499122176 = 2^22·7·17
        long t = N;
        M2 = 1;
        BITS = 0;
        while (t % 2 == 0) { t /= 2; M2 *= 2; BITS++; }
        REST = (int) t;                           // 119
        g2 = pow(2, REST);                        // 阶 = M2

        long invG = modInverse(g2, P);
        negPow2 = new long[BITS];
        negPow2[0] = invG;
        for (int k = 1; k < BITS; k++) negPow2[k] = negPow2[k - 1] * negPow2[k - 1] % P;

        long hRest = pow(2, M2);                  // 阶 = REST
        restPow = new long[REST];
        restPow[0] = 1;
        for (int j = 1; j < REST; j++) restPow[j] = restPow[j - 1] * hRest % P;

        invM2modRest = modInverse(M2 % REST, REST);
    }

    static long solve(long a, long b) {
        long A = dlog(a), B = dlog(b);
        if (A < 0 || B < 0) return -1;
        for (int s = 0; s <= 8; s++) {            // i+j = s：r 随 s 单调增，先命中即最小
            if ((A + B + (long) s * (N % 3)) % 3 != 0) continue;
            for (int i = 0; i <= s; i++) {
                long x = A + (long) i * N;
                long y = B + (long) (s - i) * N;
                long w = (2 * x - y) / 3, l = (2 * y - x) / 3;
                if ((2 * x - y) % 3 == 0 && (2 * y - x) % 3 == 0 && w >= 0 && l >= 0) {
                    return (x + y) / 3;
                }
            }
        }
        return -1;
    }

    /** 求 x 使 2^x ≡ a (mod P)，返回 [0, N) 内的值；a 不在 ⟨2⟩ 内返回 -1 */
    static long dlog(long a) {
        // ① 2 的幂部分：t = a^REST = g2^(x mod M2)
        long t = pow(a, REST);
        long x2 = 0, cur = t;
        for (int k = 0; k < BITS; k++) {
            long z = cur;
            for (int j = 0; j < BITS - 1 - k; j++) z = z * z % P;   // cur^{2^(BITS-1-k)}
            if (z != 1) {
                x2 |= 1L << k;
                cur = cur * negPow2[k] % P;
            }
        }
        if (pow(g2, x2) != t) return -1;          // 不在子群里
        // ② 7·17 部分：a^M2 = hRest^(x mod REST)
        long t2 = pow(a, M2);
        int rRest = -1;
        for (int j = 0; j < REST; j++) {
            if (restPow[j] == t2) { rRest = j; break; }
        }
        if (rRest < 0) return -1;
        // ③ CRT：x ≡ x2 (mod M2)，x ≡ rRest (mod REST)
        long u = ((rRest - x2) % REST + REST) % REST * invM2modRest % REST;
        return x2 + (long) M2 * u;
    }

    static long pow(long a, long e) {
        long r = 1;
        a %= P;
        while (e > 0) {
            if ((e & 1) == 1) r = r * a % P;
            a = a * a % P;
            e >>= 1;
        }
        return r;
    }

    static long modInverse(long a, long m) {
        long g = m, x = 0, x1 = 1, aa = a;
        while (aa != 0) {
            long q = g / aa;
            long tmp = g - q * aa; g = aa; aa = tmp;
            tmp = x - q * x1; x = x1; x1 = tmp;
        }
        return (x % m + m) % m;
    }

    static class FastReader {
        private final InputStream in = System.in;
        private final byte[] buf = new byte[1 << 16];
        private int len = 0, ptr = 0;

        private int read() throws IOException {
            if (ptr >= len) { len = in.read(buf); ptr = 0; if (len <= 0) return -1; }
            return buf[ptr++];
        }

        int nextInt() throws IOException { return (int) nextLong(); }

        long nextLong() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            boolean neg = false;
            if (c == '-') { neg = true; c = read(); }
            long v = 0;
            while (c > ' ') { v = v * 10 + c - '0'; c = read(); }
            return neg ? -v : v;
        }
    }
}
