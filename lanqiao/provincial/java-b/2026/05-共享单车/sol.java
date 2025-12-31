// 蓝桥杯 2026 省赛 Java B 组 · E · 共享单车
// 算法：两数组排序后做「第 i 辆车配第 j 个车位」的 DP（最优匹配保持顺序），滚动数组；复杂度 O(n*m)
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
        int n = fs.nextInt(), m = fs.nextInt();
        long[] a = new long[n], b = new long[m];
        for (int i = 0; i < n; i++) a[i] = fs.nextInt();
        for (int j = 0; j < m; j++) b[j] = fs.nextInt();
        Arrays.sort(a);
        Arrays.sort(b);

        final long INF = Long.MAX_VALUE / 4;
        long[] prev = new long[m + 1];      // 0 辆车：代价 0
        long[] cur = new long[m + 1];
        for (int i = 1; i <= n; i++) {
            cur[0] = INF;
            for (int j = 1; j <= m; j++) {
                long best = cur[j - 1];                       // 第 j 个车位空着
                if (prev[j - 1] < INF) {
                    long v = prev[j - 1] + Math.abs(a[i - 1] - b[j - 1]);
                    if (v < best) best = v;
                }
                cur[j] = best;
            }
            long[] tmp = prev;
            prev = cur;
            cur = tmp;
        }
        System.out.println(prev[m]);
    }
}
