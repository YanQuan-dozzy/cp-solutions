// 蓝桥杯 2023 国赛 Java A 组 · A · X 质数（结果填空）
// 组别：Java A 组
// 洛谷 P12233  https://www.luogu.com.cn/problem/P12233
// 提交蓝桥杯时把类名改成 Main
//
// 思路：埃氏筛出 1e6 以内的质数；对每个 n，枚举它的数位子集（n ≤ 1e6 至多 7 位，
//      非空子集至多 2^7-1=127 个），把子集里的数位按原顺序拼成 P，只要有一个 P 是质数，
//      n 就是 X 质数。K=0 对应"一个数位都不删"，即 n 自身是质数也算。
// 复杂度：O(MAXN·loglogMAXN + MAXN·2^7)。
// 答案：989457
import java.io.*;

public class sol {
    static final int MAXN = 1000000;
    static boolean[] isPrime = new boolean[MAXN + 1];
    static int[] dig = new int[10];   // 数位，低位在前

    public static void main(String[] args) {
        // 埃氏筛
        java.util.Arrays.fill(isPrime, true);
        isPrime[0] = isPrime[1] = false;
        for (int i = 2; (long) i * i <= MAXN; i++) {
            if (isPrime[i]) {
                for (int j = i * i; j <= MAXN; j += i) isPrime[j] = false;
            }
        }

        int ans = 0;
        for (int n = 1; n <= MAXN; n++) {
            if (isXPrime(n)) ans++;
        }
        System.out.println(ans);   // 989457
    }

    /** 判断 n 是否为 X 质数：存在一个非空数位子集，按原序拼成的数是质数 */
    static boolean isXPrime(int n) {
        int m = 0, t = n;
        while (t > 0) {
            dig[m++] = t % 10;
            t /= 10;
        }
        int total = 1 << m;
        for (int mask = 1; mask < total; mask++) {   // 枚举非空子集
            int val = 0;
            for (int i = m - 1; i >= 0; i--) {       // 从高位往低位拼，保证原顺序
                if ((mask >> i & 1) == 1) val = val * 10 + dig[i];
            }
            if (isPrime[val]) return true;           // val ≤ n ≤ 1e6，可直接查表
        }
        return false;
    }
}
