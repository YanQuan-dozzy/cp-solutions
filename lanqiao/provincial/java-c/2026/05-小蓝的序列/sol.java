// 蓝桥杯 2026 省赛 Java C 组 · E · 小蓝的序列
// 算法：奇数位全取同一个数 x、偶数位全取同一个数 y（x≠y），分别求两侧的出现次数最大值与
//       不同值的次大值，答案 = n − 最多能保留的个数；复杂度 O(n + 值域)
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
        int n = fs.nextInt();
        final int MAXA = 1000000;
        int[] odd = new int[MAXA + 1];
        int[] even = new int[MAXA + 1];
        for (int i = 1; i <= n; ++i) {
            int x = fs.nextInt();
            if ((i & 1) == 1) ++odd[x];
            else ++even[x];
        }

        // 奇数位：出现次数最多的值 ox1（次数 c1）与不同值的次大次数 c2
        int ox1 = 0, oc1 = -1, oc2 = -1;
        for (int v = 0; v <= MAXA; ++v) {
            int c = odd[v];
            if (c > oc1) { oc2 = oc1; oc1 = c; ox1 = v; }
            else if (c > oc2) oc2 = c;
        }
        // 偶数位同理
        int ey1 = 0, ec1 = -1, ec2 = -1;
        for (int v = 0; v <= MAXA; ++v) {
            int c = even[v];
            if (c > ec1) { ec2 = ec1; ec1 = c; ey1 = v; }
            else if (c > ec2) ec2 = c;
        }

        int keep;
        if (ox1 != ey1) keep = oc1 + ec1;              // 两值不同，各取最优
        else keep = Math.max(oc1 + ec2, oc2 + ec1);    // 撞值：一个用最优、另一个用次优
        if (keep < 0) keep = 0;
        System.out.println(n - keep);
    }
}
