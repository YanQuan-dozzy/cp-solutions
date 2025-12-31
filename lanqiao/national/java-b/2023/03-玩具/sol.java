// 蓝桥杯 2023 国赛 Java B 组 · C · 玩具
// 洛谷 P12218  https://www.luogu.com.cn/problem/P12218
// 思路：把 2n 个重量排序后，最小的与最大的配对、次小与次大配对……（交叉配对），乘积之和最小。
// 交换论证：对 a≤b≤c≤d，相邻配对 ab+cd ≥ 交叉配对 ad+bc，差为 (c-b)(d-a) ≥ 0。
// 复杂度：排序 O(n log n)，累加 O(n)；答案用 long（n≤1e5，w≤1e5，和 ≤1e15）。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        StringTokenizer st = new StringTokenizer(br.readLine());
        int m = 2 * n;
        long[] w = new long[m];
        for (int i = 0; i < m; i++) w[i] = Long.parseLong(st.nextToken());
        Arrays.sort(w);
        long ans = 0;
        for (int i = 0; i < n; i++) ans += w[i] * w[m - 1 - i];
        System.out.println(ans);
    }
}
