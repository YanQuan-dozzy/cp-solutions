// 蓝桥杯 2024 国赛 Java B 组 · C · 美丽区间
// 算法：按规则从左到右划分区间——每个区间左端点 L 固定，右端点从 L+K 起向后找第一个
//       与 L 互质的 R；记录各区间右端点，询问 n 时二分落在第几个区间
// 复杂度：预处理 O(区间数 × 少量 gcd)，每次询问 O(log 区间数)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int K = Integer.parseInt(br.readLine().trim());
        int T = Integer.parseInt(br.readLine().trim());
        int[] q = new int[T];
        int maxN = 0;
        for (int i = 0; i < T; i++) {
            q[i] = Integer.parseInt(br.readLine().trim());
            if (q[i] > maxN) maxN = q[i];
        }

        // rights[i]：第 i+1 个美丽区间的右端点
        ArrayList<Integer> rights = new ArrayList<>();
        int L = 1;
        while (true) {
            int R = L + K;
            while (gcd(L, R) != 1) R++;
            rights.add(R);
            if (R >= maxN) break;
            L = R + 1;
        }

        StringBuilder sb = new StringBuilder();
        for (int n : q) {
            // 找第一个右端点 >= n 的区间（二分下界）
            int lo = 0, hi = rights.size() - 1, ans = hi;
            while (lo <= hi) {
                int mid = (lo + hi) >>> 1;
                if (rights.get(mid) >= n) { ans = mid; hi = mid - 1; }
                else lo = mid + 1;
            }
            sb.append(ans + 1).append('\n');
        }
        System.out.print(sb);
    }

    static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
}
