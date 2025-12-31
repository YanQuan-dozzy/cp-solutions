// 蓝桥杯 2026 省赛 Java B 组 · H · 回程
// 算法：先求不花机会时 n 到各点的最短路（拿到 X 之前的代价），再以 X 为起点跑「用了几次机会」的 4 层 Dijkstra；复杂度 O((n+m) log n)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    static final long INF = Long.MAX_VALUE / 4;

    static class FastScanner {
        private final InputStream in = System.in;
        private final byte[] buf = new byte[1 << 16];
        private int ptr = 0, len = 0;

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
                x = x * 10 + c - '0';
                c = read();
            }
            return x;
        }
    }

    /** 二叉堆：同时存 key 与节点编号，避免装箱 */
    static class Heap {
        long[] key = new long[1 << 12];
        int[] val = new int[1 << 12];
        int size = 0;

        void push(long k, int v) {
            if (size == key.length) {
                long[] nk = new long[size << 1];
                int[] nv = new int[size << 1];
                System.arraycopy(key, 0, nk, 0, size);
                System.arraycopy(val, 0, nv, 0, size);
                key = nk;
                val = nv;
            }
            int i = size++;
            key[i] = k;
            val[i] = v;
            while (i > 0) {
                int p = (i - 1) >> 1;
                if (key[p] <= key[i]) break;
                long tk = key[p]; key[p] = key[i]; key[i] = tk;
                int tv = val[p]; val[p] = val[i]; val[i] = tv;
                i = p;
            }
        }

        boolean isEmpty() {
            return size == 0;
        }

        int topVal;
        long topKey;

        void pop() {
            topKey = key[0];
            topVal = val[0];
            size--;
            if (size > 0) {
                key[0] = key[size];
                val[0] = val[size];
                int i = 0;
                while (true) {
                    int l = i * 2 + 1, r = l + 1, m = i;
                    if (l < size && key[l] < key[m]) m = l;
                    if (r < size && key[r] < key[m]) m = r;
                    if (m == i) break;
                    long tk = key[m]; key[m] = key[i]; key[i] = tk;
                    int tv = val[m]; val[m] = val[i]; val[i] = tv;
                    i = m;
                }
            }
        }
    }

    static int n, m;
    static int[] head, to, wei, nxt;
    static int ecnt = 0;

    static void addEdge(int u, int v, int w) {
        to[ecnt] = v;
        wei[ecnt] = w;
        nxt[ecnt] = head[u];
        head[u] = ecnt++;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        n = fs.nextInt();
        m = fs.nextInt();
        int X = fs.nextInt();
        head = new int[n + 1];
        java.util.Arrays.fill(head, -1);
        to = new int[2 * m];
        wei = new int[2 * m];
        nxt = new int[2 * m];
        for (int i = 0; i < m; i++) {
            int u = fs.nextInt(), v = fs.nextInt(), w = fs.nextInt();
            addEdge(u, v, w);
            addEdge(v, u, w);
        }

        // 1) 不使用机会：从 n 出发的普通最短路
        long[] plain = new long[n + 1];
        java.util.Arrays.fill(plain, INF);
        Heap h = new Heap();
        plain[n] = 0;
        h.push(0, n);
        while (!h.isEmpty()) {
            h.pop();
            long d = h.topKey;
            int v = h.topVal;
            if (d > plain[v]) continue;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                long nd = d + wei[e];
                if (nd < plain[u]) {
                    plain[u] = nd;
                    h.push(nd, u);
                }
            }
        }

        // 2) 从 X 出发，state = v * 4 + 已用机会数
        long[] dist = new long[(n + 1) * 4];
        java.util.Arrays.fill(dist, INF);
        dist[X * 4] = 0;
        h.push(0, X * 4);
        while (!h.isEmpty()) {
            h.pop();
            long d = h.topKey;
            int state = h.topVal;
            if (d > dist[state]) continue;
            int v = state >> 2, used = state & 3;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                int s1 = u * 4 + used;
                long nd = d + wei[e];
                if (nd < dist[s1]) {
                    dist[s1] = nd;
                    h.push(nd, s1);
                }
                if (used < 3) {
                    int s2 = u * 4 + used + 1;
                    long nd2 = d + 1;
                    if (nd2 < dist[s2]) {
                        dist[s2] = nd2;
                        h.push(nd2, s2);
                    }
                }
            }
        }

        long ans = plain[1];
        if (plain[X] < INF) {
            for (int c = 0; c < 4; c++) {
                if (dist[1 * 4 + c] < INF) ans = Math.min(ans, plain[X] + dist[1 * 4 + c]);
            }
        }
        System.out.println(ans >= INF ? -1 : ans);
    }
}
