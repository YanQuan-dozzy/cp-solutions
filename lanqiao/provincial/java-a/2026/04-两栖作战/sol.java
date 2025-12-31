// 蓝桥杯 2026 省赛 Java A 组 · D · 两栖作战
// 算法：把「同地形连通块内移动」看成 0 权、「换地形」看成 1 权，按距离分层做 0-1 BFS：
//       每层先把 cur 里的格子沿同色邻居无限扩展，异色邻居放进 nxt，本层结束后整体进入下一层；复杂度 O(N^2)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    // st[i]：0 未入队，1 在当前层，2 在下一层，3 已确定最小代价
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        byte[] g = new byte[n * n];
        for (int i = 0; i < n; ++i) {
            String row = fs.nextToken();
            for (int j = 0; j < n; ++j) g[i * n + j] = (byte) (row.charAt(j) - '0');
        }
        int total = n * n;
        int target = total - 1;

        byte[] st = new byte[total];
        int[] cur = new int[1 << 12];
        int[] nxt = new int[1 << 12];
        int curCnt = 0, nxtCnt = 0;

        st[0] = 1;
        cur[curCnt++] = 0;
        int d = 0;

        while (curCnt > 0 || nxtCnt > 0) {
            if (curCnt == 0) {                       // 本层处理完毕
                int[] t = cur; cur = nxt; nxt = t;
                curCnt = nxtCnt; nxtCnt = 0;
                ++d;
            }
            int c = cur[--curCnt];
            if (st[c] == 3) continue;
            st[c] = 3;
            if (c == target) { System.out.println(d); return; }

            int r = c / n, cl = c - r * n;
            byte col = g[c];
            for (int dir = 0; dir < 4; ++dir) {
                int v;
                if (dir == 0) { if (r == 0) continue; v = c - n; }
                else if (dir == 1) { if (r + 1 == n) continue; v = c + n; }
                else if (dir == 2) { if (cl == 0) continue; v = c - 1; }
                else { if (cl + 1 == n) continue; v = c + 1; }
                if (g[v] == col) {                   // 0 权：留在本层
                    if (st[v] == 0 || st[v] == 2) {
                        st[v] = 1;
                        if (curCnt == cur.length) cur = grow(cur);
                        cur[curCnt++] = v;
                    }
                } else {                             // 1 权：进入下一层
                    if (st[v] == 0) {
                        st[v] = 2;
                        if (nxtCnt == nxt.length) nxt = grow(nxt);
                        nxt[nxtCnt++] = v;
                    }
                }
            }
        }
        System.out.println(-1);
    }

    static int[] grow(int[] a) {
        int[] b = new int[a.length << 1];
        System.arraycopy(a, 0, b, 0, a.length);
        return b;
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
        String nextToken() {
            int c = read();
            while (c != -1 && (c <= ' ' || c > '~')) c = read();
            StringBuilder sb = new StringBuilder();
            while (c > ' ' && c <= '~') { sb.append((char) c); c = read(); }
            return sb.toString();
        }
    }
}
