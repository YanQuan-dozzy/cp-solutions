// 蓝桥杯 2025 国赛 Java B 组 · G · 瓷砖填充
// 算法：按列做状态 DP，状态 = 一列上下两块瓷砖的数字，仅保留上下互质的组合；
//       相邻两列要求同行左右数字互质。数字 {6,1,5} 中 6 与 6、5 与 5 不互质，1 与谁都互质。
// 复杂度 O(9^2 * N)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class sol {
    static final long MOD = 1_000_000_007L;

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());

        int[] v = {6, 1, 5};
        List<int[]> states = new ArrayList<>();
        for (int a : v) {
            for (int b : v) {
                if (gcd(a, b) == 1) states.add(new int[]{a, b});
            }
        }
        int sz = states.size();
        long[] dp = new long[sz];
        Arrays.fill(dp, 1);   // 第一列：每个合法状态各一种

        for (int col = 1; col < n; col++) {
            long[] nd = new long[sz];
            for (int j = 0; j < sz; j++) {
                long s = 0;
                int[] c = states.get(j);
                for (int i = 0; i < sz; i++) {
                    int[] prev = states.get(i);
                    if (gcd(prev[0], c[0]) == 1 && gcd(prev[1], c[1]) == 1) {
                        s += dp[i];
                    }
                }
                nd[j] = s % MOD;
            }
            dp = nd;
        }

        long ans = 0;
        for (long x : dp) ans = (ans + x) % MOD;
        System.out.println(ans);
    }

    static int gcd(int a, int b) {
        return b == 0 ? a : gcd(b, a % b);
    }
}
