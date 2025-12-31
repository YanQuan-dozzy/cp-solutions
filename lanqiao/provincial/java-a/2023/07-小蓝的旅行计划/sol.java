// 蓝桥杯 2023 省赛 Java A 组 · G · 小蓝的旅行计划
// 算法：把「在第 i 站加 x_i 升」写成前缀购买量 S_i，约束 R_i ≤ S_i ≤ P_i（P 为前缀路程，R_i = max(0, P_{i+1}-m)），
//       目标是 Σ Cost_i·(S_i-S_{i-1}) 最小。按站从左到右，堆里按油价取最便宜的站补足 S_j，
//       每次能补多少受「区间内剩余油箱空间的最小值」限制，用线段树维护 headroom = P_i - S_i 的区间最小值；复杂度 O(n log n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.util.PriorityQueue;

public class sol {

    static int n;
    static long[] mn, lazy, base;

    static void build(int node, int l, int r) {
        if (l == r) { mn[node] = base[l]; return; }
        int mid = (l + r) >>> 1;
        build(node << 1, l, mid);
        build(node << 1 | 1, mid + 1, r);
        mn[node] = Math.min(mn[node << 1], mn[node << 1 | 1]);
    }

    static void apply(int node, long v) { mn[node] += v; lazy[node] += v; }

    static void push(int node) {
        if (lazy[node] != 0) {
            apply(node << 1, lazy[node]);
            apply(node << 1 | 1, lazy[node]);
            lazy[node] = 0;
        }
    }

    static void rangeAdd(int node, int l, int r, int ql, int qr, long v) {
        if (ql <= l && r <= qr) { apply(node, v); return; }
        push(node);
        int mid = (l + r) >>> 1;
        if (ql <= mid) rangeAdd(node << 1, l, mid, ql, qr, v);
        if (qr > mid) rangeAdd(node << 1 | 1, mid + 1, r, ql, qr, v);
        mn[node] = Math.min(mn[node << 1], mn[node << 1 | 1]);
    }

    static long rangeMin(int node, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mn[node];
        push(node);
        int mid = (l + r) >>> 1;
        long res = Long.MAX_VALUE;
        if (ql <= mid) res = rangeMin(node << 1, l, mid, ql, qr);
        if (qr > mid) res = Math.min(res, rangeMin(node << 1 | 1, mid + 1, r, ql, qr));
        return res;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        n = fs.nextInt();
        long m = fs.nextLong();
        long[] dis = new long[n], cost = new long[n], lim = new long[n];
        for (int i = 0; i < n; i++) { dis[i] = fs.nextLong(); cost[i] = fs.nextLong(); lim[i] = fs.nextLong(); }

        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < n; i++) {
            if (dis[i] > m) { sb.append(-1).append('\n'); System.out.print(sb); return; }   // 一箱油跑不完全程
        }
        long[] P = new long[n + 1];
        for (int i = 0; i < n; i++) P[i + 1] = P[i] + dis[i];

        // 线段树维护 headroom_i = P_i - S_i，初始 S_i = 0
        base = new long[n + 1];
        for (int i = 1; i <= n; i++) base[i] = P[i];
        mn = new long[4 * n + 8];
        lazy = new long[4 * n + 8];
        build(1, 1, n);

        PriorityQueue<long[]> pq = new PriorityQueue<>((u, v) -> Long.compare(u[0], v[0]));   // {cost, 站点}
        long[] bought = new long[n + 1];
        long ans = 0;

        for (int j = 1; j <= n - 1; j++) {
            pq.add(new long[]{cost[j - 1], j});
            long need = P[j + 1] - m;
            if (need < 0) need = 0;
            while (true) {
                long Sj = P[j] - rangeMin(1, 1, n, j, j);
                if (Sj >= need) break;
                while (!pq.isEmpty()) {                       // 淘汰容量用尽 / 油箱已满的站
                    long[] top = pq.peek();
                    int k = (int) top[1];
                    if (bought[k] >= lim[k - 1] || rangeMin(1, 1, n, k, n) <= 0) { pq.poll(); continue; }
                    break;
                }
                if (pq.isEmpty()) { sb.append(-1).append('\n'); System.out.print(sb); return; }
                long[] top = pq.peek();
                int k = (int) top[1];
                long room = rangeMin(1, 1, n, k, n);
                long amt = Math.min(need - Sj, Math.min(lim[k - 1] - bought[k], room));
                ans += amt * top[0];
                bought[k] += amt;
                rangeAdd(1, 1, n, k, n, -amt);
            }
        }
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
