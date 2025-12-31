// 蓝桥杯 2026 省赛 Java A 组 · H · 勇闯迷宫
// 算法：状态 (格子, p)，伤害只有 0/1，用 0-1 BFS（双端队列）求最短路；
//       技能「花 1 把 p 改成任意值」等价于：第 1 层每个格子的初值 = 第 0 层该格子的最小代价 + 1（对所有 p 相同），
//       再做一次 0-1 BFS，答案取两层在 T 处的最小值；复杂度 O(n·m·P)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static final int INF = 1 << 29;

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt(), m = fs.nextInt(), P = fs.nextInt();
        char[] mp = new char[n * m];
        for (int i = 0; i < n; ++i) {
            String row = fs.nextToken();
            for (int j = 0; j < m; ++j) mp[i * m + j] = row.charAt(j);
        }
        int[] col = new int[n * m];
        for (int i = 0; i < n * m; ++i) col[i] = fs.nextInt();

        int S = -1, T = -1;
        for (int i = 0; i < n * m; ++i) {
            if (mp[i] == 'S') S = i;
            if (mp[i] == 'T') T = i;
        }

        int states = n * m * P;
        // 第 0 层：从 (S, p=0) 出发
        int[] dist0 = new int[states];
        Arrays.fill(dist0, INF);
        dist0[S * P] = 0;
        Deque dq = new Deque(1 << 16);
        dq.pushFront(S * P);
        relax(dist0, dq, n, m, P, mp, col);

        // 技能：每个格子花 1 把 p 置为任意值
        int[] dist1 = new int[states];
        Arrays.fill(dist1, INF);
        dq.clear();
        for (int cell = 0; cell < n * m; ++cell) {
            if (mp[cell] == '#') continue;
            int best = INF, base = cell * P;
            for (int p = 0; p < P; ++p) if (dist0[base + p] < best) best = dist0[base + p];
            if (best >= INF) continue;
            for (int p = 0; p < P; ++p) { dist1[base + p] = best + 1; dq.pushFront(base + p); }
        }
        relax(dist1, dq, n, m, P, mp, col);

        int ans = INF;
        for (int p = 0; p < P; ++p) {
            if (dist0[T * P + p] < ans) ans = dist0[T * P + p];
            if (dist1[T * P + p] < ans) ans = dist1[T * P + p];
        }
        System.out.println(ans >= INF ? -1 : ans);
    }

    // 0-1 BFS：边权为「到达格子的属性是否等于当前 p」
    static void relax(int[] dist, Deque dq, int n, int m, int P, char[] mp, int[] col) {
        while (!dq.isEmpty()) {
            int u = dq.popFront();
            int d = dist[u];
            int cell = u / P, p = u - cell * P;
            int r = cell / m, c = cell - r * m;
            for (int k = 0; k < 5; ++k) {
                int nr = r, nc = c;
                if (k == 0) ++nc;
                else if (k == 1) --nc;
                else if (k == 2) ++nr;
                else if (k == 3) --nr;
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                int vcell = nr * m + nc;
                if (mp[vcell] == '#') continue;
                int w = (col[vcell] != p) ? 1 : 0;
                int v = vcell * P + (p + 1) % P;
                int nd = d + w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    if (w == 0) dq.pushFront(v); else dq.pushBack(v);
                }
            }
        }
    }

    static final class Deque {
        private int[] a;
        private int head, tail;
        Deque(int cap) { a = new int[cap]; head = cap >> 1; tail = head; }
        void clear() { head = a.length >> 1; tail = head; }
        boolean isEmpty() { return head == tail; }
        void pushFront(int v) {
            if (head == 0) grow();
            a[--head] = v;
        }
        void pushBack(int v) {
            if (tail == a.length) grow();
            a[tail++] = v;
        }
        int popFront() { return a[head++]; }
        private void grow() {
            int len = tail - head;
            int[] b = new int[a.length << 1];
            int nh = (b.length - len) >> 1;
            System.arraycopy(a, head, b, nh, len);
            a = b; head = nh; tail = nh + len;
        }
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
