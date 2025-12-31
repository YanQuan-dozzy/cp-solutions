// 蓝桥杯 2026 省赛 Java B 组 · G · 星座导航校准器
// 算法：N <= 15，二进制枚举所有星座方案，逐个判连通并计算精度；复杂度 O(2^N * N^2)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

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

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt(), k = fs.nextInt();
        int R = fs.nextInt(), T = fs.nextInt();
        int[] px = new int[n], py = new int[n], pp = new int[n];
        for (int i = 0; i < n; i++) {
            px[i] = fs.nextInt();
            py[i] = fs.nextInt();
            pp[i] = fs.nextInt();
        }

        double[][] dist = new double[n][n];
        boolean[][] canLink = new boolean[n][n];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                long dx = px[i] - px[j], dy = py[i] - py[j];
                double d = Math.sqrt((double) (dx * dx + dy * dy));
                dist[i][j] = d;
                canLink[i][j] = d <= R;
            }
        }

        double best = Double.NEGATIVE_INFINITY;
        int[] stk = new int[n];
        for (int mask = 1; mask < (1 << n); mask++) {
            if (Integer.bitCount(mask) < k) continue;
            // 连通性：BFS
            int start = Integer.numberOfTrailingZeros(mask);
            int top = 0, seen = 0;
            stk[top++] = start;
            seen |= 1 << start;
            while (top > 0) {
                int v = stk[--top];
                for (int j = 0; j < n; j++) {
                    if (((mask >> j) & 1) == 1 && ((seen >> j) & 1) == 0 && canLink[v][j]) {
                        seen |= 1 << j;
                        stk[top++] = j;
                    }
                }
            }
            if (seen != mask) continue;

            double value = 0;
            for (int i = 0; i < n; i++) {
                if (((mask >> i) & 1) == 0) continue;
                value += pp[i];
                for (int j = i + 1; j < n; j++) {
                    if (((mask >> j) & 1) == 0) continue;
                    double d = dist[i][j];
                    value += (double) pp[i] * pp[j] / Math.sqrt(d * d + 1.0);
                    if (d < T) value -= (T - d) * Math.min(pp[i], pp[j]);
                }
            }
            if (value > best) best = value;
        }
        System.out.println((long) Math.floor(best));
    }
}
