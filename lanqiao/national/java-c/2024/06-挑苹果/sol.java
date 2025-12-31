// 蓝桥杯 2024 国赛 Java C 组 · F · 挑苹果
// 算法：(a_i + x) mod k ≤ t 等价于余数 r_i 落在某个长度 t+1 的循环区间里，
//       于是把余数排序去重后，用双指针在环上滑一个宽 t 的窗口求最多苹果数；复杂度 O(n log n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.util.Arrays;

public class sol {

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        long k = fs.nextLong(), t = fs.nextLong();
        int[] r = new int[n];
        for (int i = 0; i < n; i++) r[i] = (int) (fs.nextLong() % k);
        if (t >= k - 1) {                       // 窗口能盖住全部余数
            System.out.println(n);
            return;
        }
        Arrays.sort(r);

        long[] val = new long[n];                // 去重后的余数
        int[] freq = new int[n];                 // 每个余数出现次数
        int m = 0;
        for (int i = 0; i < n; i++) {
            if (m > 0 && val[m - 1] == r[i]) freq[m - 1]++;
            else { val[m] = r[i]; freq[m] = 1; m++; }
        }

        long best = 0, sum = 0;
        int j = 0;
        for (int i = 0; i < m; i++) {
            while (j < i + m && val[j % m] + (long) (j / m) * k - val[i] <= t) {
                sum += freq[j % m];
                j++;
            }
            if (sum > best) best = sum;
            sum -= freq[i % m];
        }
        System.out.println(best);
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
            long v = 0;
            while (c > ' ') { v = v * 10 + (c - '0'); c = read(); }
            return v;
        }
    }
}
