// 蓝桥杯 2024 国赛 Java C 组 · D · 进制判断（题号 20130，Java 版）
// 题意：A_i 是 2/4/8/16 进制之一的写法，且原值 <= B_i；求唯一可能的原值，不唯一输出 -1。
// 做法：枚举四种进制，先校验每一数位 < 进制，再逐位累加并检测「超过 B_i 即非法」；
//       统计合法且不超过 B_i 的**进制个数**，恰好 1 个才输出其值。
// 注意：不同进制可能算出同一个值，但按「转换前用了几种进制」题意仍算多种可能 → 必须按进制计数，
//       不能按数值去重。
// 复杂度 O(n * 4 * |A|)；提交蓝桥杯时把类名改成 Main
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
            long b = fs.nextLong();
            long found = -1;
            int ways = 0;
            for (int base : BASE) {
                long v = 0;
                boolean ok = true;
                for (int k = 0; k < a.length(); k++) {
                    int d = digit(a.charAt(k));
                    if (d < 0 || d >= base) { ok = false; break; }
                    if (v > (b - d) / base) { ok = false; break; }   // v*base+d > b
                    v = v * base + d;
                }
                if (!ok) continue;
                ways++;
                found = v;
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

        long nextLong() throws IOException { return Long.parseLong(next()); }

        String next() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            StringBuilder sb = new StringBuilder();
            while (c > ' ') { sb.append((char) c); c = read(); }
            return sb.toString();
        }
    }
}
