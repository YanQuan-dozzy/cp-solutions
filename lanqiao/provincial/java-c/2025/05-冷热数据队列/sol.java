// 蓝桥杯 2025 省赛 Java C 组 · E · 冷热数据队列
// 算法：两个手写双向链表（数组下标即数据页编号）+ where 标记，删除/头插 O(1)；复杂度 O(m)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n1 = fs.nextInt(), n2 = fs.nextInt();
        int m = fs.nextInt();

        final int MAXV = 10000;
        final int h1 = MAXV + 1, t1 = MAXV + 2, h2 = MAXV + 3, t2 = MAXV + 4;
        int[] nxt = new int[MAXV + 5];
        int[] prv = new int[MAXV + 5];
        int[] where = new int[MAXV + 1];          // 0 不在，1 在 q1，2 在 q2

        nxt[h1] = t1; prv[t1] = h1; prv[h1] = -1; nxt[t1] = -1;
        nxt[h2] = t2; prv[t2] = h2; prv[h2] = -1; nxt[t2] = -1;
        int s1 = 0, s2 = 0;

        for (int i = 0; i < m; ++i) {
            int p = fs.nextInt();
            if (where[p] == 0) {
                // 不在队列：插到 q2 首部
                nxt[p] = nxt[h2]; prv[nxt[p]] = p; prv[p] = h2; nxt[h2] = p;
                where[p] = 2;
                ++s2;
                while (s2 > n2) {                 // 冷队列满了：淘汰尾部
                    int v = prv[t2];
                    nxt[prv[v]] = t2; prv[t2] = prv[v];
                    where[v] = 0;
                    --s2;
                }
            } else {
                int from = where[p];
                nxt[prv[p]] = nxt[p]; prv[nxt[p]] = prv[p];   // 先从原队列摘下来
                if (from == 1) --s1; else --s2;
                // 插到 q1 首部
                nxt[p] = nxt[h1]; prv[nxt[p]] = p; prv[p] = h1; nxt[h1] = p;
                where[p] = 1;
                ++s1;
                while (s1 > n1) {                 // 热队列满了：尾部淘汰
                    int v = prv[t1];
                    nxt[prv[v]] = t1; prv[t1] = prv[v];
                    --s1;
                    if (s2 < n2) {                // q2 未满就移入 q2 首部
                        nxt[v] = nxt[h2]; prv[nxt[v]] = v; prv[v] = h2; nxt[h2] = v;
                        where[v] = 2;
                        ++s2;
                    } else {
                        where[v] = 0;
                    }
                }
            }
        }

        StringBuilder sb = new StringBuilder();
        sb.append(join(nxt, h1, t1)).append('\n');
        sb.append(join(nxt, h2, t2)).append('\n');
        System.out.print(sb);
    }

    private static String join(int[] nxt, int head, int tail) {
        StringBuilder b = new StringBuilder();
        for (int v = nxt[head]; v != tail; v = nxt[v]) {
            if (b.length() > 0) b.append(' ');
            b.append(v);
        }
        return b.toString();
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
