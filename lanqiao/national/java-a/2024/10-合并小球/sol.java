// 蓝桥杯 2024 国赛 Java A 组 · J · 合并小球
// 洛谷 P12293  https://www.luogu.com.cn/problem/P12293
// 提交蓝桥杯时把类名改成 Main
//
// 题意：n 个小球在数轴上，每秒各球以 1/2 概率右移一步、1/2 概率不动；到达 T 立即取走。
//       相邻两球若「左球右移、右球不动」则合并，合并球继承右球位置，数字取两者乘积。
//       求全部取走时数字之和的期望，模 998244353。
//
// 解法（O(T^2 + n^2)）：
// 1) 合并是「左并入右、位置取右」，且合并后新球每秒仍独立地以 1/2 右移，与右簇原本的运动同分布。
//    于是把第 i 个球看成一列独立的惰性游走 S_i(t) = x_i + Bin(t,1/2)：簇 [l,r] 的位置轨迹恒等于
//    S_r，两个相邻簇是否合并只取决于两簇代表球的两列游走。
// 2) 两球合并概率 f(d,r)（间距 d、右球距 T 还有 r 步）。消去「两球都不动」的自环后，每步等概率取
//    「间距-1」「间距+1 且 r-1」「r-1」，故 3f(d,r) = f(d-1,r) + f(d+1,r-1) + f(d,r-1)，
//    边界 f(0,r)=1、f(d,0)=0。
// 3) 挤压引理：S_l 与 S_r 相遇时 l..r 之间的簇全被挤到同一位置（说明早已合并），故
//    G(l,r) := P(l..r 全在同一簇) = f(x_r-x_l, T-x_r)，与中间的球无关。
// 4) 块是极大区间，容斥得 P([l,r] 恰为一个簇) = G(l,r) - G(l-1,r) - G(l,r+1) + G(l-1,r+1)。
// 5) 按期望线性性 E = Σ_{l<=r} (Π y_i) · P([l,r] 恰为一个簇)。
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class sol {
    static final long MOD = 998244353L;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int n = Integer.parseInt(st.nextToken());
        int T = Integer.parseInt(st.nextToken());
        int[] x = new int[n];
        long[] y = new long[n];
        for (int i = 0; i < n; i++) {
            st = new StringTokenizer(br.readLine());
            x[i] = Integer.parseInt(st.nextToken());
            y[i] = Long.parseLong(st.nextToken()) % MOD;
        }

        // f[d][r]：间距 d、右球距 T 还有 r 步时的合并概率
        int M = 2 * T + 6;
        long[][] f = new long[M][M];
        for (int r = 0; r < M; r++) f[0][r] = 1;          // 间距 0 即已合并
        long inv3 = modPow(3, MOD - 2);
        for (int r = 1; r < M; r++) {
            for (int d = 1; d + 1 < M; d++) {
                long v = (f[d - 1][r] + f[d + 1][r - 1] + f[d][r - 1]) % MOD;
                f[d][r] = v * inv3 % MOD;
            }
        }

        long ans = 0;
        for (int l = 0; l < n; l++) {
            long prod = 1;                                // Π y_{l..r}
            for (int r = l; r < n; r++) {
                prod = prod * y[r] % MOD;
                long pb = (g(f, x, n, T, l, r) - g(f, x, n, T, l - 1, r)
                        - g(f, x, n, T, l, r + 1) + g(f, x, n, T, l - 1, r + 1)) % MOD;
                pb = (pb + 2 * MOD) % MOD;                // 容斥结果落在 (-2MOD, 2MOD)
                ans = (ans + pb * prod) % MOD;
            }
        }
        System.out.println(ans);
    }

    /** G(l,r)：球 l..r 全在同一簇的概率；越界为 0，单点为 1。 */
    static long g(long[][] f, int[] x, int n, int T, int l, int r) {
        if (l < 0 || r >= n || l > r) return 0;
        if (l == r) return 1;
        int d = x[r] - x[l], rem = T - x[r];
        return f[d][rem];
    }

    static long modPow(long b, long e) {
        long r = 1;
        b %= MOD;
        while (e > 0) {
            if ((e & 1) == 1) r = r * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        return r;
    }
}
