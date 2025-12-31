// 蓝桥杯 2024 国赛 Java C 组 · C · 存钱
// 算法：余额全部换成「分」做整数运算，日息 = floor(余额分 / 20000)（0.005% = 5e-5，不足 1 分舍去）
// 复杂度 O(M)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;

public class sol {

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int m = fs.nextInt();
        long bal = 0;                        // 余额，单位：分
        StringBuilder sb = new StringBuilder(m * 12);
        for (int i = 0; i < m; i++) {
            long a = toCents(fs.next());     // 当天净存取，单位：分
            bal += bal / 20000;              // 先结息（天数按题意：上一天余额参与下一天的利息）
            bal += a;
            sb.append(bal / 100).append('.').append(bal % 100 < 10 ? "0" : "").append(bal % 100).append('\n');
        }
        System.out.print(sb);
    }

    // 形如 "10000.00" / "-0.5" / "0" 的实数 → 分
    static long toCents(String s) {
        boolean neg = false;
        int p = 0;
        if (s.charAt(0) == '-') { neg = true; p = 1; }
        int dot = s.indexOf('.', p);
        long v;
        if (dot < 0) {
            v = parseLong(s, p, s.length()) * 100;
        } else {
            long ip = dot > p ? parseLong(s, p, dot) : 0;
            int fl = s.length() - dot - 1;
            long fp = fl == 0 ? 0 : parseLong(s, dot + 1, Math.min(s.length(), dot + 3));
            if (fl == 1) fp *= 10;           // 只有一位小数时补 0
            v = ip * 100 + fp;
        }
        return neg ? -v : v;
    }

    static long parseLong(String s, int l, int r) {
        long v = 0;
        for (int i = l; i < r; i++) v = v * 10 + (s.charAt(i) - '0');
        return v;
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
