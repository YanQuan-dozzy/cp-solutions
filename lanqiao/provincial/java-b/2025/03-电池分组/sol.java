// 蓝桥杯 2025 省赛 Java B 组 · C · 电池分组
// 算法：全部元素异或为 0 才可能两组异或和相等（此时任取非空真子集即可）；复杂度 O(sum N)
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
        StringBuilder sb = new StringBuilder();
        int T = fs.nextInt();
        for (int tc = 0; tc < T; tc++) {
            int n = fs.nextInt();
            int x = 0;
            for (int i = 0; i < n; i++) x ^= fs.nextInt();
            sb.append(x == 0 ? "YES" : "NO").append('\n');
        }
        System.out.print(sb);
    }
}
