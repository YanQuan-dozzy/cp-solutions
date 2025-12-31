// 蓝桥杯 2023 国赛 Java B 组 · B · 逆元
// 洛谷 P12217  https://www.luogu.com.cn/problem/P12217
// 思路：M=2146516019 为质数，区间 [1,233333333] 内没有 M 的倍数，每个数都有逆元。
// 用连续整数逆元的线性递推：inv[1]=1，inv[i]=M-(M/i)*inv[M%i] mod M，O(N) 求全部逆元后按位异或。
// 答案（离线跑出）：1307261675；本程序按递推复现该结果（数组约占 933MB，属结果填空题的离线计算程序）。
// 提交蓝桥杯时把类名改成 Main
public class sol {
    static final int N = 233333333;
    static final int M = 2146516019;

    public static void main(String[] args) {
        int[] inv = new int[N + 1];
        inv[1] = 1;
        for (int i = 2; i <= N; i++) {
            inv[i] = (int) (M - (long) inv[M % i] * (M / i) % M);
        }
        long ans = inv[1];
        for (int i = 2; i <= N; i++) ans ^= inv[i];
        System.out.println(ans);
    }
}
