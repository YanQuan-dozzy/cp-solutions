// 蓝桥杯 2024 国赛 Java C 组 · B · 六一儿童节
// 算法：按 6421 的余数分类。x 与 x+6421 余数相同、指数 mod 6420 恰好多 1，
//       固定余数 r 后可以逐项乘 r 递推 r^x，整体 O(N) 次模乘
// 复杂度 O(N + 6421 log 6420)，N = 20240601
// 提交蓝桥杯时把类名改成 Main
public class sol {
    static final int P = 6421, PHI = 6420;   // 6421 是质数，φ(6421) = 6420

    public static void main(String[] args) {
        long N = 20240601L;
        int[] cnt = new int[P];               // cnt[f]：有多少个 x 满足 x^x ≡ f (mod 6421)

        for (int r = 1; r < P; r++) {          // r = x mod 6421，r = 0 单独处理
            int e = r % PHI;                   // x = r 时的指数
            long pw = modPow(r, e);
            for (long x = r; x <= N; x += P) {
                cnt[(int) pw]++;
                pw = pw * r % P;               // 指数 +1，等价于再乘一次 r
            }
        }
        cnt[0] = (int) (N / P);                // x 为 6421 的倍数时 x^x 含因子 6421，恒 ≡ 0

        long ans = 0;
        for (int f = 0; f < P; f++) {
            if (cnt[f] == 0) continue;
            int g = (P - f) % P;
            if (g == f) ans += (long) cnt[f] * (cnt[f] - 1) / 2;   // 2f ≡ 0，同组内两两配对
            else if (f < g) ans += (long) cnt[f] * cnt[g];         // 与互补余数配对，只算一次
        }
        System.out.println(ans);
    }

    static long modPow(long b, long e) {
        long r = 1;
        b %= P;
        while (e > 0) {
            if ((e & 1) == 1) r = r * b % P;
            b = b * b % P;
            e >>= 1;
        }
        return r;
    }
}
