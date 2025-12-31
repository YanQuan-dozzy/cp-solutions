// 蓝桥杯 2026 省赛 Java A 组 · C · 连续打卡
// 算法：日期转成「距 1970-01-01 的天数」（days_from_civil），排序去重后数最长连续段；复杂度 O(N log N)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    // 公历 -> 天数编号（1970-01-01 为 0），相邻日期恰好差 1
    static long daysFromCivil(long y, int m, int d) {
        y -= (m <= 2) ? 1 : 0;
        long era = (y >= 0 ? y : y - 399) / 400;
        long yoe = y - era * 400;                                   // [0, 399]
        long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;   // [0, 365]
        long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;            // [0, 146096]
        return era * 146097 + doe - 719468;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        long[] v = new long[n];
        for (int i = 0; i < n; ++i) {
            String s = fs.nextToken();          // YYYY-MM-DD
            int y = Integer.parseInt(s.substring(0, 4));
            int m = Integer.parseInt(s.substring(5, 7));
            int d = Integer.parseInt(s.substring(8, 10));
            v[i] = daysFromCivil(y, m, d);
        }
        Arrays.sort(v);
        int best = 1, cur = 1;
        for (int i = 1; i < n; ++i) {
            if (v[i] == v[i - 1]) continue;                 // 同一天多次打卡只算一天
            if (v[i] == v[i - 1] + 1) ++cur; else cur = 1;
            if (cur > best) best = cur;
        }
        System.out.println(best);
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
        String nextToken() {
            int c = read();
            while (c != -1 && (c <= ' ' || c > '~')) c = read();
            StringBuilder sb = new StringBuilder();
            while (c > ' ' && c <= '~') { sb.append((char) c); c = read(); }
            return sb.toString();
        }
    }
}
