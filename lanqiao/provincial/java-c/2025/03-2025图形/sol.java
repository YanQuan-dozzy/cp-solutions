// 蓝桥杯 2025 省赛 Java C 组 · C · 2025图形
// 算法：第 i 行整体左移一位，故第 i 行第 j 列是 "2025"[(i + j) % 4]；复杂度 O(hw)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int h = fs.nextInt(), w = fs.nextInt();
        final char[] pat = {'2', '0', '2', '5'};
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) sb.append(pat[(i + j) & 3]);
            sb.append('\n');
        }
        System.out.print(sb);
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
