// 蓝桥杯 2023 省赛 Java A 组 · C · 平均
// 算法：每种数字保留代价最小的 n/10 个，其余强制改掉，贪心求和；复杂度 O(n log n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;

public class sol {

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        int keep = n / 10, cnt[] = new int[10];
        int[][] cost = new int[10][];
        int[] a = new int[n], b = new int[n];
        for (int i = 0; i < n; i++) { a[i] = fs.nextInt(); b[i] = fs.nextInt(); cnt[a[i]]++; }
        for (int v = 0; v < 10; v++) cost[v] = new int[cnt[v]];
        int[] pos = new int[10];
        for (int i = 0; i < n; i++) cost[a[i]][pos[a[i]]++] = b[i];

        long ans = 0;
        for (int v = 0; v < 10; v++) {
            int[] c = cost[v];
            java.util.Arrays.sort(c);
            int extra = c.length - keep;                       // 这种数字多出来的个数，必须改掉
            for (int i = 0; i < extra; i++) ans += c[i];       // 改掉代价最小的那些
        }
        StringBuilder sb = new StringBuilder();
        sb.append(ans).append('\n');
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
