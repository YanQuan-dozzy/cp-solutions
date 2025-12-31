// 蓝桥杯 2025 省赛 Java B 组 · E · 爆破
// 算法：把圆看作点，两点连边代价为 max(0, 圆心距 - r_i - r_j)，求最小生成树（Prim O(n^2)）
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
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
            int c, r = 0;
            boolean neg = false;
            do {
                c = read();
            } while (c <= ' ' && c != -1);
            if (c == '-') {
                neg = true;
                c = read();
            }
            while (c > ' ') {
                r = r * 10 + (c - '0');
                c = read();
            }
            return neg ? -r : r;
        }
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        double[] x = new double[n], y = new double[n], r = new double[n];
        for (int i = 0; i < n; i++) {
            x[i] = fs.nextInt();
            y[i] = fs.nextInt();
            r[i] = fs.nextInt();
        }

        double[] dist = new double[n];
        boolean[] vis = new boolean[n];
        Arrays.fill(dist, Double.MAX_VALUE);
        double ans = 0;
        dist[0] = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            for (int i = 0; i < n; i++)
                if (!vis[i] && (u == -1 || dist[i] < dist[u])) u = i;
            vis[u] = true;
            ans += dist[u];
            for (int v = 0; v < n; v++) {
                if (vis[v]) continue;
                double dx = x[u] - x[v], dy = y[u] - y[v];
                double w = Math.sqrt(dx * dx + dy * dy) - r[u] - r[v];
                if (w < 0) w = 0;
                if (w < dist[v]) dist[v] = w;
            }
        }

        StringBuilder sb = new StringBuilder();
        sb.append(String.format(Locale.US, "%.2f", ans)).append('\n');
        System.out.print(sb);
    }
}
