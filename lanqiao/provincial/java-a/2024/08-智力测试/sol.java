// 蓝桥杯 2024 省赛 Java A 组 · H · 智力测试
// 与 2024 省赛研究生组 F 题同题：
// 行列各自按不同值分层，走法 = C(u+v,u) × 中间各层行数之积 × 中间各层列数之积；
// 层数差为 0 时必须已经站在目标行/列上。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static final long MOD = 1000000007L;

    static long pow(long b, long e) {
        long r = 1; b %= MOD;
        while (e > 0) {
            if ((e & 1) == 1) r = r * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        return r;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt(), m = fs.nextInt(), T = fs.nextInt();
        long[] R = new long[n + 1], C = new long[m + 1];
        for (int i = 1; i <= n; ++i) R[i] = fs.nextInt();
        for (int j = 1; j <= m; ++j) C[j] = fs.nextInt();

        int[] lvR = new int[n + 1], lvC = new int[m + 1];
        long[] preR = build(R, n, lvR);
        long[] preC = build(C, m, lvC);

        int L = n + m + 5;
        long[] fac = new long[L + 1], ifac = new long[L + 1];
        fac[0] = 1;
        for (int i = 1; i <= L; ++i) fac[i] = fac[i - 1] * i % MOD;
        ifac[L] = pow(fac[L], MOD - 2);
        for (int i = L; i > 0; --i) ifac[i - 1] = ifac[i] * i % MOD;

        StringBuilder out = new StringBuilder();
        while (T-- > 0) {
            int sr = fs.nextInt(), sc = fs.nextInt(), tr = fs.nextInt(), tc = fs.nextInt();
            int u = lvR[tr] - lvR[sr], v = lvC[tc] - lvC[sc];
            if (u < 0 || v < 0) { out.append(0).append('\n'); continue; }
            if (u == 0 && sr != tr) { out.append(0).append('\n'); continue; }
            if (v == 0 && sc != tc) { out.append(0).append('\n'); continue; }
            long ans = fac[u + v] * ifac[u] % MOD * ifac[v] % MOD;
            if (u > 0) ans = ans * preR[lvR[tr]] % MOD * pow(preR[lvR[sr] + 1], MOD - 2) % MOD;
            if (v > 0) ans = ans * preC[lvC[tc]] % MOD * pow(preC[lvC[sc] + 1], MOD - 2) % MOD;
            out.append(ans).append('\n');
        }
        System.out.print(out);
    }

    // 返回值 pre[k] = 第 0..k-1 层的个数之积（模 MOD）
    static long[] build(long[] a, int len, int[] lv) {
        long[] v = new long[len];
        System.arraycopy(a, 1, v, 0, len);
        Arrays.sort(v);
        int uniq = 0;
        for (int i = 0; i < len; ++i) {
            if (i == 0 || v[i] != v[i - 1]) v[uniq++] = v[i];
        }
        long[] cnt = new long[uniq];
        for (int i = 1; i <= len; ++i) {
            int lo = 0, hi = uniq - 1, pos = 0;
            while (lo <= hi) {
                int mid = (lo + hi) >>> 1;
                if (v[mid] <= a[i]) { pos = mid; lo = mid + 1; } else hi = mid - 1;
            }
            lv[i] = pos;
            ++cnt[pos];
        }
        long[] pre = new long[uniq + 1];
        pre[0] = 1;
        for (int i = 0; i < uniq; ++i) pre[i + 1] = pre[i] * cnt[i] % MOD;
        return pre;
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
