// 蓝桥杯 2023 国赛 Java A 组 · C · 整数变换
// 组别：Python A 组 · Java A 组
// 洛谷 P10985  https://www.luogu.com.cn/problem/P10985
// 提交蓝桥杯时把类名改成 Main
//
// 思路：设 n = 10a + b，则 digitSum(n) = digitSum(a) + b，
//      一步之后 n' = 10a + b - digitSum(a) - b = 10a - digitSum(a)，
//      也就是"每步只需对 n/10 求数位和"。n ≤ 1e9 时数位和 ≤ 81，
//      步数约为 n/40 量级（最坏约 2.5e7），用分块数位和表把每步压到 O(1)。
// 复杂度：O(步数) ≈ O(n / 平均数位和)，实测 1e9 秒级以内。
import java.io.*;

public class sol {
    // 0..9999 的数位和表，求任意 ≤1e9 的数的数位和只需 3 次查表
    static final int[] DS = new int[10000];
    static {
        for (int i = 1; i < 10000; i++) DS[i] = DS[i / 10] + i % 10;
    }

    /** O(1) 数位和：n ≤ 1e9 */
    static int digitSum(long n) {
        return DS[(int) (n % 10000)] + DS[(int) (n / 10000 % 10000)] + DS[(int) (n / 100000000 % 100)];
    }

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        long n = Long.parseLong(br.readLine().trim());
        long steps = 0;
        while (n > 0) {
            // n = 10a + b 时，n - digitSum(n) = 10a - digitSum(a)
            n = 10 * (n / 10) - digitSum(n / 10);
            steps++;
        }
        System.out.println(steps);
    }
}
