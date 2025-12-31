// 蓝桥杯 2025 国赛 Java B 组 · E · 情绪链路
// 算法：把一段区间整体乘 k，区间和由 S 变为 k*S，总分变化 (k-1)*S；
//       因此答案 = 原总和 + (k-1)*最大非空连续子段和（Kadane）。
// 复杂度 O(N)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class sol {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int n = Integer.parseInt(st.nextToken());
        long k = Long.parseLong(st.nextToken());
        st = new StringTokenizer(br.readLine());

        long sum = 0;          // 原总和
        long best = Long.MIN_VALUE; // 最大非空连续子段和
        long cur = 0;          // 以当前位置结尾的子段和
        for (int i = 0; i < n; i++) {
            long a = Long.parseLong(st.nextToken());
            sum += a;
            cur = Math.max(a, cur + a);
            best = Math.max(best, cur);
        }
        long ans = sum + (k - 1) * best;
        System.out.println(ans);
    }
}
