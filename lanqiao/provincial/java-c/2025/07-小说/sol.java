// 蓝桥杯 2025 省赛 Java C 组 · G · 小说
// 算法：类型 3 把序列切成若干段，首尾两段各只能放 1 章，两端各丢 n−2 章，上界 2n²−3n+4 且可达；复杂度 O(1)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        long n = fs.nextLong();
        if (n == 1) {
            System.out.println(1);          // 只有「1 知道了真相」一章
        } else {
            System.out.println(2 * n * n - 3 * n + 4);   // n=2 -> 6，n=3 -> 13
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
        long nextLong() {
            int c, sgn = 1;
            long r = 0;
            do { c = read(); } while (c != -1 && (c < '0' || c > '9') && c != '-');
            if (c == '-') { sgn = -1; c = read(); }
            while (c >= '0' && c <= '9') { r = r * 10 + c - '0'; c = read(); }
            return r * sgn;
        }
    }
}
