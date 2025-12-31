// 蓝桥杯 2024 国赛 Java B 组 · F · 分组
// 算法：排序后双指针贪心——把最小的未配对分数与「最小的、达到它两倍」的分数配成一组；
//       剩余分数可随意并入已有组（并入不会破坏 max ≥ 2·min），所以最大组数等于最大配对数。
// 复杂度 O(n log n)；提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        StringTokenizer st = new StringTokenizer(br.readLine());
        long[] a = new long[n];
        for (int i = 0; i < n; i++) a[i] = Long.parseLong(st.nextToken());
        Arrays.sort(a);

        int i = 0, j = n / 2, ans = 0;
        while (i < n / 2 && j < n) {
            if (a[j] >= 2 * a[i]) {
                ans++;
                i++;
                j++;
            } else {
                j++; // 当前较大值还不够两倍，继续往后找
            }
        }
        System.out.println(ans);
    }
}
