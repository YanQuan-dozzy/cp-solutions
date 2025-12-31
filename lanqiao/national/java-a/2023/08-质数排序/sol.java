// 蓝桥杯 2023 国赛 Java A 组 · H · 质数排序
// 组别：Java A 组
// 洛谷 P12237  https://www.luogu.com.cn/problem/P12237
// 提交蓝桥杯时把类名改成 Main
//
// 思路（按位置分类 + 期望计数）：
//  设质数下标共 m 个（下标从 1 开始），非质数下标 k = n - m 个。
//  排序只发生在质数下标上，所以一次质数排序后的逆序对由两部分组成：
//   ① 非质数下标内部：位置不变，任一对非质数下标 (i<j) 在随机排列下 p_i > p_j 的概率 1/2
//      → 总贡献 C(k,2)·n!/2。
//   ② 质数下标与非质数下标的交叉逆序对：设某质数下标是"第 t 小的质数下标"，
//      排序后它上面放的是质数下标那些数的第 t 小值。固定一个非质数下标的位置，
//      设它上面是 v，则"第 t 小值 > v" ⟺ 质数下标里比 v 小的数 < t 个。
//      计数得到该事件在全部 n! 个排列中出现 A_t = m!·(n-1-m)!·t·C(n,m+1) 次，
//      所以该交叉对有 A_t 个排列发生"质数位更大"（若质数位在左就是逆序），
//      反过来 n!-A_t 个排列发生"非质数位更大"。
//   于是把每个质数下标按左右两侧非质数下标的个数加权求和即可。
// 复杂度：O(n) 预处理阶乘/逆元 + O(n) 求和。
import java.io.*;

public class sol {
    static final int MOD = 998244353;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        if (n < 2) {                       // 长度 1 没有逆序对
            System.out.println(0);
            return;
        }

        // 线性筛求 1..n 内的质数个数，并记录每个位置是否质数
        boolean[] isPrime = new boolean[n + 1];
        java.util.Arrays.fill(isPrime, 2, n + 1, true);
        for (int i = 2; (long) i * i <= n; i++) {
            if (isPrime[i]) for (int j = i * i; j <= n; j += i) isPrime[j] = false;
        }
        int m = 0;
        for (int i = 2; i <= n; i++) if (isPrime[i]) m++;
        int k = n - m;

        long[] fact = new long[n + 1];
        fact[0] = 1;
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        long[] invFact = new long[n + 1];
        invFact[n] = modPow(fact[n], MOD - 2);
        for (int i = n; i > 0; i--) invFact[i - 1] = invFact[i] * i % MOD;

        long nFact = fact[n];
        long inv2 = (MOD + 1) / 2;

        // ① 非质数下标内部的逆序对期望
        long ans = (long) k % MOD * ((k - 1) % MOD + MOD) % MOD * inv2 % MOD * inv2 % MOD * nFact % MOD;

        // ② 交叉逆序对
        long comb = comb(n, m + 1, fact, invFact);       // C(n, m+1)
        long base = fact[m] * fact[n - 1 - m] % MOD * comb % MOD;   // A_t 去掉因子 t
        long nonPrimeBefore = 0;                          // 当前质数位左侧的非质数位个数
        int rank = 0;                                     // 当前质数位是第几小的质数位
        for (int q = 1; q <= n; q++) {
            if (isPrime[q]) {
                rank++;
                long At = base * rank % MOD;              // 该质数位"比非质数位大"的排列数
                long after = k - nonPrimeBefore;          // 右侧非质数位个数
                long greater = At;                        // 质数位更大
                long less = (nFact - At % MOD + MOD) % MOD;
                // 质数位在左、值更大 → 逆序；非质数位在左、质数位更小 → 逆序
                ans = (ans + after % MOD * greater) % MOD;
                ans = (ans + nonPrimeBefore % MOD * less) % MOD;
            } else {
                nonPrimeBefore++;
            }
        }
        System.out.println(ans % MOD);
    }

    static long comb(int n, int r, long[] fact, long[] invFact) {
        if (r < 0 || r > n) return 0;
        return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
    }

    static long modPow(long a, long e) {
        long r = 1;
        a %= MOD;
        while (e > 0) {
            if ((e & 1) == 1) r = r * a % MOD;
            a = a * a % MOD;
            e >>= 1;
        }
        return r;
    }
}
