// 蓝桥杯 2026 省赛 Java C 组 · D · 音乐节拍器
// 算法：枚举每个时刻 t∈[1,T]，统计有多少个周期整除 t，等于 K 就计数；复杂度 O(N·T)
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

        int nextInt() throws IOException {
            int c = read();
            while (c <= ' ' && c != -1) c = read();
            int x = 0;
            while (c > ' ') {
                x = x * 10 + (c - '0');
                c = read();
            }
            return x;
        }
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(new BufferedInputStream(System.in));
        int n = fs.nextInt(), t = fs.nextInt(), k = fs.nextInt();
        int[] p = new int[n];
        for (int i = 0; i < n; ++i) p[i] = fs.nextInt();

        // 统计每个时刻被多少个周期整除
        int[] hit = new int[t + 1];
        for (int i = 0; i < n; ++i) {
            for (int x = p[i]; x <= t; x += p[i]) ++hit[x];
        }
        long ans = 0;
        for (int x = 1; x <= t; ++x) if (hit[x] == k) ++ans;
        System.out.println(ans);
    }
}
