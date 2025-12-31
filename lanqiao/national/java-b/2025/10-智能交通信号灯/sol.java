// 蓝桥杯 2025 国赛 Java B 组 · J · 智能交通信号灯
// 算法：mex(a,b) 只可能是 1/2/3：pair 不含 1 →1；含 1 不含 2 →2；同时含 1 和 2 →3。
//       区间内设 c1 个 1、c2 个 2，共 n 个位置，则
//       总和 = C(n,2) + 含 1 的对数 + (1,2) 对数
//            = C(n,2) + [c1*(n-c1)+C(c1,2)] + c1*c2。
//       两个树状数组分别维护值 1、值 2 的位置，支持单点修改与区间计数。
// 复杂度 O((N+M) log N)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class sol {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int N = Integer.parseInt(st.nextToken());
        int M = Integer.parseInt(st.nextToken());
        int[] A = new int[N + 1];
        BIT bit1 = new BIT(N);
        BIT bit2 = new BIT(N);

        st = new StringTokenizer(br.readLine());
        for (int i = 1; i <= N; i++) {
            A[i] = Integer.parseInt(st.nextToken());
            if (A[i] == 1) bit1.add(i, 1);
            else if (A[i] == 2) bit2.add(i, 1);
        }

        StringBuilder sb = new StringBuilder();
        for (int q = 0; q < M; q++) {
            st = new StringTokenizer(br.readLine());
            int op = Integer.parseInt(st.nextToken());
            if (op == 1) {
                int l = Integer.parseInt(st.nextToken());
                int r = Integer.parseInt(st.nextToken());
                long c1 = bit1.range(l, r);
                long c2 = bit2.range(l, r);
                long n = r - l + 1;
                long base = n * (n - 1) / 2;
                long contain1 = c1 * (n - c1) + c1 * (c1 - 1) / 2;
                long ans = base + contain1 + c1 * c2;
                sb.append(ans).append('\n');
            } else {
                int k = Integer.parseInt(st.nextToken());
                int x = Integer.parseInt(st.nextToken());
                if (A[k] == 1) bit1.add(k, -1);
                else if (A[k] == 2) bit2.add(k, -1);
                A[k] = x;
                if (A[k] == 1) bit1.add(k, 1);
                else if (A[k] == 2) bit2.add(k, 1);
            }
        }
        System.out.print(sb);
    }

    static class BIT {
        final int[] tree;
        final int n;
        BIT(int n) { this.n = n; tree = new int[n + 1]; }
        void add(int i, int v) {
            for (; i <= n; i += i & -i) tree[i] += v;
        }
        int sum(int i) {
            int s = 0;
            for (; i > 0; i -= i & -i) s += tree[i];
            return s;
        }
        int range(int l, int r) { return sum(r) - sum(l - 1); }
    }
}
