// 蓝桥杯 2023 国赛 Java B 组 · A · 互质
// 洛谷 P12216  https://www.luogu.com.cn/problem/P12216
// 思路：2023 = 7 × 17²，与 2023 互质即不被 7、17 整除；用容斥或欧拉函数计数。
// [1, 2023^2023] 恰好含 2023^2022 个完整的 [1,2023] 周期，每个周期有 φ(2023)=1632 个互质数。
// 答案 = 1632 × 2023^2022 mod (10^9+7)，快速幂 O(log 2023)。
// 提交蓝桥杯时把类名改成 Main
public class sol {
    static final long MOD = 1000000007L;

    public static void main(String[] args) {
        long ans = 1632L * pow(2023L, 2022) % MOD;
        System.out.println(ans);
    }

    /** 快速幂：base^exp mod MOD */
    static long pow(long base, int exp) {
        long res = 1, t = base % MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) res = res * t % MOD;
            t = t * t % MOD;
            exp >>= 1;
        }
        return res;
    }
}
