// 蓝桥杯 2026 省赛 Java C 组 · C · 幸运约会日
// 算法：每组日期求年、月、日三个数的数位和并判等；复杂度 O(T·log Y)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.io.InputStream;

public class sol {
    static final class FastScanner {
        private final InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int len, ptr;

        FastScanner(InputStream is) { in = is; }

        private int read() throws IOException {
            if (ptr >= len) {
                len = in.read(buf);
                ptr = 0;
                if (len <= 0) return -1;
            }
            return buf[ptr++];
        }

        long nextLong() throws IOException {
            int c = read();
            while (c <= ' ' && c != -1) c = read();
            long x = 0;
            while (c > ' ') {
                x = x * 10 + (c - '0');
                c = read();
            }
            return x;
        }
    }

    static long digitSum(long x) {
        long s = 0;
        while (x > 0) {
            s += x % 10;
            x /= 10;
        }
        return s;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(new BufferedInputStream(System.in));
        int t = (int) fs.nextLong();
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < t; ++i) {
            long y = fs.nextLong(), m = fs.nextLong(), d = fs.nextLong();
            long sy = digitSum(y), sm = digitSum(m), sd = digitSum(d);
            sb.append(sy == sm && sm == sd ? "YES\n" : "NO\n");
        }
        System.out.print(sb);
    }
}
