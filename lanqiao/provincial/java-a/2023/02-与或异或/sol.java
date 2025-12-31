// 蓝桥杯 2023 省赛 Java A 组 · B · 与或异或
// 算法：共 10 个门（4+3+2+1），每个门独立取与/或/异或三种之一，3^10 = 59049 种组合全部枚举，统计末值为 1 的方案数；复杂度 O(3^10)
// 提交蓝桥杯时把类名改成 Main
public class sol {

    static final int[] IN = {1, 0, 1, 0, 1};

    public static void main(String[] args) {
        int ans = 0;
        int[] ops = new int[10];
        int total = 59049;                        // 3^10
        for (int mask = 0; mask < total; mask++) {
            int t = mask;
            for (int i = 0; i < 10; i++) { ops[i] = t % 3; t /= 3; }
            int[] cur = IN.clone();
            int idx = 0;
            while (cur.length > 1) {
                int[] nxt = new int[cur.length - 1];
                for (int j = 0; j + 1 < cur.length; j++) {
                    int op = ops[idx++];
                    nxt[j] = (op == 0) ? (cur[j] & cur[j + 1])
                           : (op == 1) ? (cur[j] | cur[j + 1])
                                       : (cur[j] ^ cur[j + 1]);
                }
                cur = nxt;
            }
            if (cur[0] == 1) ans++;
        }
        System.out.println(ans);
    }
}
