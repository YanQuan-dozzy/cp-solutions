// 蓝桥杯 2022 省赛 Java B 组 · E · 求阶乘
// 算法：末尾 0 的个数 = N! 中因子 5 的个数，关于 N 单调不减，二分最小的 N；复杂度 O(log^2 K)
// 提交蓝桥杯时把类名改成 Main
import java.io.IOException;

public class sol {
    public static void main(String[] args) throws Exception {
        long k = nextLong();
        long lo = 0, hi = 5_000_000_000_000_000_000L;   // 5e18，足以覆盖 1e18 个 0
        while (lo < hi) {
            long mid = lo + (hi - lo) / 2;
            if (zeros(mid) >= k) hi = mid;
            else lo = mid + 1;
        }
        // 末尾 0 的个数只在 5 的倍数处跳变，可能整个 K 都取不到
        System.out.println(zeros(lo) == k ? lo : -1L);
    }

    // N! 末尾 0 的个数 = floor(N/5) + floor(N/25) + ...
    static long zeros(long n) {
        long r = 0;
        for (long p = 5; p <= n; ) {
            r += n / p;
            if (p > n / 5) break;                      // 防溢出
            p *= 5;
        }
        return r;
    }

    static long nextLong() throws IOException {
        long r = 0;
        int c;
        while ((c = System.in.read()) != -1 && (c < '0' || c > '9')) { /* 跳过空白 */ }
        while (c >= '0' && c <= '9') {
            r = r * 10 + (c - '0');
            c = System.in.read();
        }
        return r;
    }
}
