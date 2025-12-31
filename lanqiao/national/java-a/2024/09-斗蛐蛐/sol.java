// 蓝桥杯 2024 国赛 Java A 组 · I · 斗蛐蛐
// 洛谷 P12292  https://www.luogu.com.cn/problem/P12292
// 状态：(存活集合 mask, 当前行动者 u)。行动者等概率选顺/逆时针攻击该方向第一只存活蛐蛐；
//       攻击成功（概率 a_u）打倒目标、转入更小存活集合；失败（1-a_u）站位不变，
//       行动权统一交给顺时针下一只存活蛐蛐。
// 对固定存活集合，失败分支只连向顺时针后继，形成环上递推 x_u = c_u + b_u·x_succ(u)，
// 成功分支进入已算好的更小集合；按环轮换展开求解。每个目标幸存者单独跑一遍 DP。
// 复杂度 O(n · 2^n · n^2)，n ≤ 15；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.ArrayList;
import java.util.List;
import java.util.StringTokenizer;

public class sol {
    static int n;
    static long mod;
    static long[] atk;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        n = Integer.parseInt(st.nextToken());
        mod = Long.parseLong(st.nextToken());
        atk = new long[n];
        st = new StringTokenizer(br.readLine());
        for (int i = 0; i < n; i++) atk[i] = Long.parseLong(st.nextToken());

        long inv2 = (mod + 1) / 2;
        int full = (1 << n) - 1;

        // 按存活数量分组，便于从小到大 DP
        List<List<Integer>> byCnt = new ArrayList<>(n + 1);
        for (int k = 0; k <= n; k++) byCnt.add(new ArrayList<>());
        for (int mask = 0; mask <= full; mask++)
            byCnt.get(Integer.bitCount(mask)).add(mask);

        long[] ans = new long[n];

        // 固定目标幸存者 target，跑一遍状压 DP；ans[target] = 全集、初始行动者 0 时的概率
        for (int target = 0; target < n; target++) {
            long[][] f = new long[1 << n][n];

            for (int k = 1; k <= n; k++) {
                for (int mask : byCnt.get(k)) {
                    List<Integer> alive = new ArrayList<>();
                    for (int i = 0; i < n; i++)
                        if ((mask >> i & 1) == 1) alive.add(i);

                    if (k == 1) {
                        f[mask][alive.get(0)] = alive.get(0) == target ? 1 : 0;
                        continue;
                    }

                    long[] c = new long[n], b = new long[n];
                    for (int ii = 0; ii < k; ii++) {
                        int u = alive.get(ii);
                        int cw = alive.get((ii + 1) % k);
                        int ccw = alive.get((ii - 1 + k) % k);

                        int mc = mask ^ (1 << cw);                  // 顺时针攻击成功
                        int acw = nextClockwise(mc, u);
                        long kcw = f[mc][acw];

                        int mcc = mask ^ (1 << ccw);               // 逆时针攻击成功
                        int accw = nextClockwise(mcc, u);
                        long kccw = f[mcc][accw];

                        c[u] = atk[u] * ((kcw + kccw) % mod) % mod * inv2 % mod;
                        b[u] = (1 - atk[u] % mod + mod) % mod;
                    }

                    // 环上递推 x_v = c_v + b_v·x_succ(v)，轮换展开
                    long B = 1;
                    for (int u : alive) B = B * b[u] % mod;
                    long den = (1 - B + mod) % mod;
                    long invDen = modPow(den, mod - 2);

                    for (int t = 0; t < k; t++) {
                        long num = 0, prod = 1;
                        for (int step = 0; step < k; step++) {
                            int u = alive.get((t + step) % k);
                            num = (num + prod * c[u]) % mod;
                            prod = prod * b[u] % mod;
                        }
                        f[mask][alive.get(t)] = num * invDen % mod;
                    }
                }
            }
            ans[target] = f[full][0];
        }

        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < n; i++)
            sb.append(ans[i]).append(i + 1 == n ? '\n' : ' ');
        System.out.print(sb);
    }

    // 在 mask 中 u 的顺时针下一只存活蛐蛐
    static int nextClockwise(int mask, int u) {
        for (int step = 1; step <= n; step++) {
            int v = (u + step) % n;
            if ((mask >> v & 1) == 1) return v;
        }
        return u;
    }

    static long modPow(long x, long e) {
        long r = 1;
        while (e > 0) {
            if ((e & 1) == 1) r = r * x % mod;
            x = x * x % mod;
            e >>= 1;
        }
        return r;
    }
}
