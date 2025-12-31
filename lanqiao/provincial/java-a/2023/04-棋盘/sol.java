// 蓝桥杯 2023 省赛 Java A 组 · D · 棋盘
// 算法：二维差分，每次矩形取反等价于在差分矩阵上四个角异或 1，最后二维前缀和还原；复杂度 O(n^2 + m)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;

public class sol {

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt(), m = fs.nextInt();
        int w = n + 2;
        int[] diff = new int[(n + 2) * (n + 2)];
        for (int k = 0; k < m; k++) {
            int x1 = fs.nextInt(), y1 = fs.nextInt(), x2 = fs.nextInt(), y2 = fs.nextInt();
            diff[x1 * w + y1] ^= 1;
            diff[x1 * w + (y2 + 1)] ^= 1;
            diff[(x2 + 1) * w + y1] ^= 1;
            diff[(x2 + 1) * w + (y2 + 1)] ^= 1;
        }
        StringBuilder sb = new StringBuilder(n * (n + 1));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                diff[i * w + j] ^= diff[(i - 1) * w + j] ^ diff[i * w + (j - 1)] ^ diff[(i - 1) * w + (j - 1)];
                sb.append((char) ('0' + diff[i * w + j]));
            }
            sb.append('\n');
        }
        System.out.print(sb);
    }

    static class FastScanner {
        private final BufferedInputStream in = new BufferedInputStream(System.in);
        private final byte[] buf = new byte[1 << 16];
        private int len = 0, ptr = 0;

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
            while (c <= ' ') c = read();
            int sgn = 1;
            if (c == '-') { sgn = -1; c = read(); }
            int v = 0;
            while (c > ' ') { v = v * 10 + (c - '0'); c = read(); }
            return v * sgn;
        }
    }
}
