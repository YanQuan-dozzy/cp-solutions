// 蓝桥杯 2026 省赛 Java A 组 · F · 子树染色
// 算法：自底向上贪心。记 sz[x] 为子树大小、cnt[x] 为子树已染色数；若 x 是关键节点且
//       cnt[x] < ceil(sz[x]/2)，就在 x 子树里再补若干个（子树里随便挑，对祖先贡献相同）；复杂度 O(n)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt(), m = fs.nextInt();
        boolean[] key = new boolean[n + 1];
        for (int i = 0; i < m; ++i) key[fs.nextInt()] = true;

        int[] head = new int[n + 1];
        java.util.Arrays.fill(head, -1);
        int[] to = new int[2 * (n - 1)], nxtEdge = new int[2 * (n - 1)];
        int ec = 0;
        for (int i = 0; i < n - 1; ++i) {
            int a = fs.nextInt(), b = fs.nextInt();
            to[ec] = b; nxtEdge[ec] = head[a]; head[a] = ec++;
            to[ec] = a; nxtEdge[ec] = head[b]; head[b] = ec++;
        }

        // 迭代 DFS 求拓扑序（根 = 1）
        int[] parent = new int[n + 1];
        int[] order = new int[n];
        int[] stk = new int[n];
        int sp = 0, oc = 0;
        stk[sp++] = 1;
        parent[1] = 0;
        while (sp > 0) {
            int u = stk[--sp];
            order[oc++] = u;
            for (int e = head[u]; e != -1; e = nxtEdge[e]) {
                int v = to[e];
                if (v == parent[u]) continue;
                parent[v] = u;
                stk[sp++] = v;
            }
        }

        int[] sz = new int[n + 1];
        int[] cnt = new int[n + 1];
        java.util.Arrays.fill(sz, 1);
        long ans = 0;
        for (int i = n - 1; i >= 0; --i) {
            int v = order[i];
            if (key[v]) {
                int need = (sz[v] + 1) / 2;      // ceil(s/2)
                if (cnt[v] < need) { ans += need - cnt[v]; cnt[v] = need; }
            }
            if (parent[v] != 0) {
                sz[parent[v]] += sz[v];
                cnt[parent[v]] += cnt[v];
            }
        }
        System.out.println(ans);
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
