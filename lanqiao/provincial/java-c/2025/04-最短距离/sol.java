// 蓝桥杯 2025 省赛 Java C 组 · D · 最短距离
// 算法：一维最优匹配不交叉，两边各自排序后同位配对，答案 = Σ|x_i − y_i|；复杂度 O(n log n)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        int[] x = new int[n], y = new int[n];
        for (int i = 0; i < n; ++i) x[i] = fs.nextInt();
        for (int i = 0; i < n; ++i) y[i] = fs.nextInt();
        Arrays.sort(x);
        Arrays.sort(y);
        long ans = 0;
        for (int i = 0; i < n; ++i) ans += Math.abs((long) x[i] - y[i]);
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
