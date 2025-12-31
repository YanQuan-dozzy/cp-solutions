// 蓝桥杯 2023 省赛 Java A 组 · F · 阶乘的和
// 算法：把相同 A_i 归并，v! 每凑够 v+1 个就进位成 (v+1)!，第一次出现「凑不满」的 v 即答案；复杂度 O(n log n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.util.Arrays;
import java.util.TreeMap;

public class sol {

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        long[] a = new long[n];
        for (int i = 0; i < n; i++) a[i] = fs.nextLong();
        Arrays.sort(a);

        TreeMap<Long, Long> cnt = new TreeMap<>();
        for (long v : a) cnt.merge(v, 1L, Long::sum);

        long ans = a[0];
        while (true) {
            Long c = cnt.get(ans);
            if (c == null) break;
            long next = ans + 1;
            if (c % next != 0) break;              // 剩 c%next 个 ans!，再进一位就不整除
            cnt.remove(ans);
            cnt.merge(next, c / next, Long::sum);  // 进位
            ans = next;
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

        int nextInt() throws IOException { return (int) nextLong(); }

        long nextLong() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            int sgn = 1;
            if (c == '-') { sgn = -1; c = read(); }
            long v = 0;
            while (c > ' ') { v = v * 10 + (c - '0'); c = read(); }
            return v * sgn;
        }
    }
}
