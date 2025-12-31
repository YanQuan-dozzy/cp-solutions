// 蓝桥杯 2022 省赛 Java B 组 · D · 最少刷题数
// 算法：排序后对每个学生二分"最终刷题量 b"，统计比他多/比他少的人数判定可行性；复杂度 O(n log n log A)
// 提交蓝桥杯时把类名改成 Main
import java.io.InputStream;
import java.io.IOException;
import java.util.Arrays;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        int[] a = new int[n], s = new int[n];
        int max = 0;
        for (int i = 0; i < n; i++) {
            a[i] = fs.nextInt();
            s[i] = a[i];
            if (a[i] > max) max = a[i];
        }
        Arrays.sort(s);
        StringBuilder out = new StringBuilder(n * 7);
        for (int i = 0; i < n; i++) {
            int x = a[i];
            int lo = x, hi = max;                 // b 越大越好满足，且 b = max 一定可行
            while (lo < hi) {
                int mid = (lo + hi) >>> 1;
                if (feasible(s, x, mid)) hi = mid;
                else lo = mid + 1;
            }
            if (i > 0) out.append(' ');
            out.append(lo - x);
        }
        System.out.println(out);
    }

    // 第 i 号学生把刷题量从 x 提到 b 之后，"比他多的人数 <= 比他少的人数"是否成立
    static boolean feasible(int[] s, int x, int b) {
        int less = lowerBound(s, b);          // 原本刷题量 < b 的人数（可能含自己）
        if (x < b) less--;                    // 自己已提到 b，要从"比他少"里去掉
        int more = s.length - upperBound(s, b);
        return more <= less;
    }

    static int lowerBound(int[] s, int v) {   // 第一个 >= v 的下标
        int lo = 0, hi = s.length;
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (s[mid] < v) lo = mid + 1; else hi = mid;
        }
        return lo;
    }

    static int upperBound(int[] s, int v) {   // 第一个 > v 的下标
        int lo = 0, hi = s.length;
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (s[mid] <= v) lo = mid + 1; else hi = mid;
        }
        return lo;
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int ptr = 0, len = 0;

        FastScanner(InputStream is) { in = is; }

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
            do { c = read(); } while (c != -1 && (c < '0' || c > '9') && c != '-');
            if (c == '-') { neg = true; c = read(); }
            while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = read(); }
            return neg ? -r : r;
        }
    }
}
