// 蓝桥杯 2023 省赛 Java B 组 · J · 阶乘求和
// S = 1! + 2! + ... + 202320232023!，求末 9 位：i >= 25 时 i! 已含 2^9*5^9 的因子，模 1e9 为 0。
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        final long MOD = 1000000000L;
        long fact = 1, sum = 0;
        for (int i = 1; i <= 40; ++i) {
            fact = fact * i % MOD;
            sum = (sum + fact) % MOD;
        }
        System.out.println(sum);   // 420940313
    }
}
