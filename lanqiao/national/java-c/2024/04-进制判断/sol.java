// 蓝桥杯 2024 国赛 Java C 组 · D · 进制判断
// 算法：对每个 A_i 依次试 2/4/8/16 进制，合法且值 ≤ B_i 的进制给出一个候选值；候选值唯一才输出，否则 -1
// 复杂度 O(n × |A|)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;

public class sol {
    static final int[] BASE = {2, 4, 8, 16};

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < n; i++) {
            String a = fs.next();
            long b = Long.parseLong(fs.next());
            long found = -1;
            int ways = 0;
            for (int base : BASE) {
                long v = 0;
                boolean ok = true;
                for (int k = 0; k < a.length(); k++) {
                    int d = digit(a.charAt(k));
                    if (d < 0 || d >= base) { ok = false; break; }
                    v = v * base + d;
                    if (v > b) { ok = false; break; }   // 再往后只会更大，直接剪掉
                }
                if (!ok) continue;
                if (ways == 0) { found = v; ways = 1; }
                else if (v != found) ways = 2;          // 出现第二个不同的值
            }
            sb.append(ways == 1 ? found : -1).append('\n');
        }
        System.out.print(sb);
    }

    static int digit(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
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

        int nextInt() throws IOException { return Integer.parseInt(next()); }

        String next() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            StringBuilder sb = new StringBuilder();
            while (c > ' ') { sb.append((char) c); c = read(); }
            return sb.toString();
        }
    }
}
