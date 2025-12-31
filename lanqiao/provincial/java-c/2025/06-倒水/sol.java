// 蓝桥杯 2025 省赛 Java C 组 · F · 倒水
// 算法：颜色只在 mod k 的同余类内互通，且水只能往后流，取各同余类前缀均值的下取整最小值；复杂度 O(n)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt(), k = fs.nextInt();
        long[] a = new long[n];
        for (int i = 0; i < n; ++i) a[i] = fs.nextInt();

        long ans = Long.MAX_VALUE;
        for (int r = 0; r < k && r < n; ++r) {
            long sum = 0;
            int cnt = 0;
            for (int i = r; i < n; i += k) {
                sum += a[i];
                ++cnt;
                long v = sum / cnt;      // 前 cnt 个瓶子只能自己分配
                if (v < ans) ans = v;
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
