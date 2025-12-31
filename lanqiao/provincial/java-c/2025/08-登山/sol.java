// 蓝桥杯 2025 省赛 Java C 组 · H · 登山
// 算法：四种走法两两互逆 ⇒ 可达关系是等价关系，用并查集合并「左侧最大 > 右侧最小」的相邻格，取连通块最大高度；复杂度 O(nm α)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    static int[] par;

    static int find(int x) {
        while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
        return x;
    }

    static void union(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) par[a] = b;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt(), m = fs.nextInt();
        int total = n * m;
        int[] a = new int[total];
        for (int i = 0; i < total; ++i) a[i] = fs.nextInt();

        par = new int[total];
        for (int i = 0; i < total; ++i) par[i] = i;

        int L = Math.max(n, m);
        int[] pre = new int[L], suf = new int[L];

        for (int i = 0; i < n; ++i) {                     // 行内
            int base = i * m;
            pre[0] = a[base];
            for (int j = 1; j < m; ++j) pre[j] = Math.max(pre[j - 1], a[base + j]);
            suf[m - 1] = a[base + m - 1];
            for (int j = m - 2; j >= 0; --j) suf[j] = Math.min(suf[j + 1], a[base + j]);
            for (int j = 0; j + 1 < m; ++j)
                if (pre[j] > suf[j + 1]) union(base + j, base + j + 1);
        }
        for (int j = 0; j < m; ++j) {                     // 列内
            pre[0] = a[j];
            for (int i = 1; i < n; ++i) pre[i] = Math.max(pre[i - 1], a[i * m + j]);
            suf[n - 1] = a[(n - 1) * m + j];
            for (int i = n - 2; i >= 0; --i) suf[i] = Math.min(suf[i + 1], a[i * m + j]);
            for (int i = 0; i + 1 < n; ++i)
                if (pre[i] > suf[i + 1]) union(i * m + j, (i + 1) * m + j);
        }

        int[] compMax = new int[total];
        for (int i = 0; i < total; ++i) {
            int r = find(i);
            if (a[i] > compMax[r]) compMax[r] = a[i];
        }
        long sum = 0;
        for (int i = 0; i < total; ++i) sum += compMax[find(i)];

        long q = sum / total, rem = sum % total;
        long d = (rem * 2000000L + total) / (2L * total);   // round(rem/total * 1e6)
        if (d == 1000000) { ++q; d = 0; }
        System.out.printf("%d.%06d%n", q, d);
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
