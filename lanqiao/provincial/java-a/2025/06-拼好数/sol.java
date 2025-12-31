// 蓝桥杯 2025 省赛 Java A 组 · F · 拼好数
// 算法：每个数只记 min(6, 数字 6 的个数)，枚举 (2,2,2) 三元组数与 3 的搭配，剩余贪心；复杂度 O(n1·n2)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        int[] cnt = new int[7];
        for (int i = 0; i < n; ++i) {
            long x = fs.nextLong();
            int c = 0;
            while (x > 0) {
                if (x % 10 == 6) ++c;
                x /= 10;
            }
            if (c > 6) c = 6;
            ++cnt[c];
        }

        int res = cnt[6];                 // 已含 6 个 6 的数各自成一组
        int n1 = cnt[1], n2 = cnt[2], n3 = cnt[3], n4 = cnt[4], n5 = cnt[5];
        int B = n3 + n4 + n5;             // 大数：任意两个之和都 >= 6
        int best = 0;
        for (int c222 = 0; 3 * c222 <= n2; ++c222) {
            int r2 = n2 - 3 * c222;
            int lim = Math.min(n3, r2);
            for (int x3 = 0; x3 <= lim; ++x3) {
                int po = Math.min(x3, n1);        // 3 的搭档优先用 1
                int pt = x3 - po;
                if (x3 + pt > r2) continue;
                int A = x3 + hostsAfter(n1 - po, r2 - x3 - pt, n4, n5);
                best = Math.max(best, c222 + (B + A) / 2);
            }
        }
        System.out.println(res + best);
    }

    // 给定小数（1、2）与大数（4、5）的个数，最多能有多少个大数带上小数
    private static int hostsAfter(int n1, int n2, int n4, int n5) {
        int H = 0, t;
        t = Math.min(n5, n1); H += t; n5 -= t; n1 -= t;      // 5 + 1
        t = Math.min(n4, n2); H += t; n4 -= t; n2 -= t;      // 4 + 2
        t = Math.min(n5, n2); H += t; n5 -= t; n2 -= t;      // 5 + 2
        int big = n4 + n5;
        t = Math.min(n1 / 2, big); H += t; n1 -= 2 * t; big -= t;          // 大数 + 1 + 1
        t = Math.min(Math.min(n1, n2), big); H += t; n1 -= t; n2 -= t; big -= t;  // 大数 + 1 + 2
        t = Math.min(n2 / 2, big); H += t; n2 -= 2 * t;                    // 大数 + 2 + 2
        return H;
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
