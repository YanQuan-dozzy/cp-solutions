// 蓝桥杯 2023 国赛 Java B 组 · F · 序列
// 洛谷 P12221  https://www.luogu.com.cn/problem/P12221
// 思路：对第 i 个位置，条件 a_i | i·d（d 为公差，1≤d≤n）。
// 令 g=gcd(a_i,i)，约去公因子后等价于 (a_i/g) | d，区间 [1,n] 中倍数个数为 floor(n/(a_i/g))。
// 逐位置累加即可，O(n log max a)（gcd）；答案用 long（≤ n²）。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        StringTokenizer st = new StringTokenizer(br.readLine());
        long ans = 0;
        for (int i = 1; i <= n; i++) {
            int a = Integer.parseInt(st.nextToken());
            int g = gcd(a, i);
            ans += n / (a / g);
        }
        System.out.println(ans);
    }

    static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
}
