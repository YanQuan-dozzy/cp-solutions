// 蓝桥杯 2023 省赛 Java A 组 · H · 太阳
// 算法：按高度从高到低处理。把每条线段的两个端点沿太阳光线投影到 y=0，得到 x 轴上的区间
//       （x' = (x·Y - y·X)/(Y-y)），线段被照亮 ⇔ 该区间存在未被更高线段影子覆盖的正长度部分。
//       端点用精确分数比较，离散化后线段树维护「每格的覆盖次数」，区间最小值是否为 0 即判断；复杂度 O(n log n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.math.BigInteger;
import java.util.Arrays;
import java.util.HashMap;

public class sol {

    static final class Frac implements Comparable<Frac> {
        final long n, d;

        Frac(long n, long d) {
            if (d < 0) { n = -n; d = -d; }
            this.n = n;
            this.d = d;
        }

        public int compareTo(Frac o) {
            double a = (double) n * (double) o.d;
            double b = (double) o.n * (double) d;
            if (Math.abs(a - b) > 1e10) return a < b ? -1 : 1;
            BigInteger l = BigInteger.valueOf(n).multiply(BigInteger.valueOf(o.d));
            BigInteger r = BigInteger.valueOf(o.n).multiply(BigInteger.valueOf(d));
            return l.compareTo(r);
        }

        public boolean equals(Object o) { return o instanceof Frac && compareTo((Frac) o) == 0; }

        public int hashCode() { return Double.hashCode((double) n / (double) d); }
    }

    static int size;
    static int[] min, lazy;

    static void add(int node, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) { min[node]++; lazy[node]++; return; }
        int mid = (l + r) >>> 1;
        if (lazy[node] != 0) {
            min[node << 1] += lazy[node];
            lazy[node << 1] += lazy[node];
            min[node << 1 | 1] += lazy[node];
            lazy[node << 1 | 1] += lazy[node];
            lazy[node] = 0;
        }
        if (ql <= mid) add(node << 1, l, mid, ql, qr);
        if (qr > mid) add(node << 1 | 1, mid + 1, r, ql, qr);
        min[node] = Math.min(min[node << 1], min[node << 1 | 1]);
    }

    static int query(int node, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return min[node];
        int mid = (l + r) >>> 1;
        if (lazy[node] != 0) {
            min[node << 1] += lazy[node];
            lazy[node << 1] += lazy[node];
            min[node << 1 | 1] += lazy[node];
            lazy[node << 1 | 1] += lazy[node];
            lazy[node] = 0;
        }
        int res = Integer.MAX_VALUE;
        if (ql <= mid) res = query(node << 1, l, mid, ql, qr);
        if (qr > mid) res = Math.min(res, query(node << 1 | 1, mid + 1, r, ql, qr));
        return res;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        long X = fs.nextLong(), Y = fs.nextLong();
        long[] x = new long[n], y = new long[n], len = new long[n];
        for (int i = 0; i < n; i++) { x[i] = fs.nextLong(); y[i] = fs.nextLong(); len[i] = fs.nextLong(); }

        Frac[] ls = new Frac[n], rs = new Frac[n];
        Frac[] all = new Frac[2 * n];
        for (int i = 0; i < n; i++) {
            long den = Y - y[i];                       // Y > y_i > 0，故 den > 0
            ls[i] = new Frac(x[i] * Y - y[i] * X, den);
            rs[i] = new Frac((x[i] + len[i]) * Y - y[i] * X, den);
            all[2 * i] = ls[i];
            all[2 * i + 1] = rs[i];
        }
        Arrays.sort(all);
        int m = 0;
        HashMap<Frac, Integer> id = new HashMap<>();
        for (Frac f : all) if (m == 0 || !all[m - 1].equals(f)) { all[m] = f; id.put(f, m); m++; }

        size = Math.max(1, m - 1);                     // 相邻端点之间的「格子」
        min = new int[4 * size + 8];
        lazy = new int[4 * size + 8];

        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) order[i] = i;
        Arrays.sort(order, (u, v) -> Long.compare(y[v], y[u]));   // 高的先处理

        int ans = 0;
        for (int i : order) {
            int a = id.get(ls[i]), b = id.get(rs[i]);   // 覆盖格子 [a, b-1]（1 基为 [a+1, b]）
            if (a + 1 <= b && query(1, 1, size, a + 1, b) == 0) ans++;
            if (a + 1 <= b) add(1, 1, size, a + 1, b);
        }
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
