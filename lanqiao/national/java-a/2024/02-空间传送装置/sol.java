// 蓝桥杯 2024 国赛 Java A 组 · B · 空间传送装置（结果填空）
// 洛谷 P12286  https://www.luogu.com.cn/problem/P12286
// 题意：42 阶排列，连续作用 2024 次后全体回到原位、且此前任何一天都没有全体归位，
//       即排列的阶（各循环长度 lcm）恰好为 2024 = 2^3 · 11 · 23。统计这样的排列数，模 1e9+7。
// 算法：循环类型 DP。dp[i][mask] 表示排好 i 个元素、已覆盖 8/11/23 三个因子的方案数；
//       最大标号所在环取长度 L，成环方案 C(i-1,L-1)·(L-1)! = (i-1)!/(i-L)!。
// 复杂度 O(42 · 7 · 8)；提交蓝桥杯时把类名改成 Main
public class sol {
    static final long MOD = 1000000007L;

    public static void main(String[] args) {
        final int N = 42;
        long[] fact = new long[N + 1];
        fact[0] = 1;
        for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % MOD;

        int[] lens = {1, 2, 4, 8, 11, 22, 23};

        // dp[i][mask]：i 个元素，mask 位 0=已含因子8，1=已含因子11，2=已含因子23
        long[][] dp = new long[N + 1][8];
        dp[0][0] = 1;

        for (int i = 1; i <= N; i++) {
            for (int L : lens) {
                if (L > i) continue;
                // C(i-1,L-1)·(L-1)! = (i-1)!/(i-L)!，模素数用逆元
                long ways = fact[i - 1] * modPow(fact[i - L], MOD - 2) % MOD;
                int m = 0;
                if (L % 8 == 0) m |= 1;
                if (L % 11 == 0) m |= 2;
                if (L % 23 == 0) m |= 4;
                for (int mask = 0; mask < 8; mask++) {
                    if (dp[i - L][mask] == 0) continue;
                    dp[i][mask | m] = (dp[i][mask | m] + dp[i - L][mask] * ways) % MOD;
                }
            }
        }

        System.out.println(dp[N][7]);
    }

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
