// 蓝桥杯 2026 省赛 Java A 组 · E · 奇怪的地图
// 算法：六边形网格下三个方向坐标 (x, y, x-y) 两两差 1，两点距离 = max(|dx|, |dy|, |d(x-y)|)；
//       直径只取决于三个一维极差，取 max 即可；复杂度 O(n)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        long minX = Long.MAX_VALUE, maxX = Long.MIN_VALUE;
        long minY = Long.MAX_VALUE, maxY = Long.MIN_VALUE;
        long minD = Long.MAX_VALUE, maxD = Long.MIN_VALUE;
        for (int i = 0; i < n; ++i) {
            long x = fs.nextLong(), y = fs.nextLong();
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            if (y < minY) minY = y;
            if (y > maxY) maxY = y;
            long dd = x - y;
            if (dd < minD) minD = dd;
            if (dd > maxD) maxD = dd;
        }
        long ans = Math.max(maxX - minX, Math.max(maxY - minY, maxD - minD));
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
        long nextLong() {
            int c, sgn = 1;
            long r = 0;
            do { c = read(); } while (c != -1 && (c < '0' || c > '9') && c != '-');
            if (c == '-') { sgn = -1; c = read(); }
            while (c >= '0' && c <= '9') { r = r * 10 + c - '0'; c = read(); }
            return r * sgn;
        }
        int nextInt() { return (int) nextLong(); }
    }
}
