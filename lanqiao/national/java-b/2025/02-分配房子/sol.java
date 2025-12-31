// 蓝桥杯 2025 国赛 Java B 组 · B · 分配房子
// 算法：把每层的居民排布看成一条 01 串，居民相邻对数 = 居民数 - 居民游程数；
//       两层合计相邻对 2601 对（记录 5202 次，每对被两端各记录一次），故总游程数 = N - 2601；
//       长度 N、恰有 R 个游程的 01 串共 2*C(N-1, R-1) = 2*C(20255201, 2601) 条，模 1e9+7。
// 复杂度 O(2601)；提交蓝桥杯时把类名改成 Main
public class sol {
    static final long MOD = 1_000_000_007L;

    public static void main(String[] args) {
        long n = 20255201;          // N - 1
        long k = 2601;              // C(n, k) 中的 k
        long num = 1, den = 1;
        for (long i = 0; i < k; i++) {
            num = num * ((n - i) % MOD) % MOD;   // 分子 n*(n-1)*...*(n-k+1)
            den = den * (i + 1) % MOD;           // 分母 k!
        }
        long ans = 2L * num % MOD * modPow(den, MOD - 2) % MOD;
        System.out.println(ans);
    }

    // 快速幂求逆元（MOD 为质数）
    static long modPow(long a, long e) {
        long r = 1;
        while (e > 0) {
            if ((e & 1) == 1) r = r * a % MOD;
            a = a * a % MOD;
            e >>= 1;
        }
        return r;
    }
}
