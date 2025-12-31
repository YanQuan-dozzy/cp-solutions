// 蓝桥杯 2024 省赛 Java B 组 · B · 类斐波那契循环数
// 算法：枚举 0..1e7，递推生成数列并滑动窗口求和，超过 N 即停止；复杂度 O(N·n)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    // 判断 N 是否出现在它自己生成的类斐波那契数列中
    static boolean isFibLike(long N) {
        int[] rev = new int[20];
        int n = 0;
        long t = N;
        while (t > 0) {
            rev[n++] = (int) (t % 10);
            t /= 10;
        }
        int[] a = new int[128];
        for (int i = 0; i < n; i++) a[i] = rev[n - 1 - i];   // 高位在前
        int len = n;
        long sum = 0;                                        // 当前窗口（最近 n 项）之和
        for (int i = 0; i < n; i++) sum += a[i];
        int head = 0;
        while (sum <= N) {
            if (sum == N) return true;                       // 下一项恰好等于 N
            long oldest = a[head++];                          // 移出窗口的最旧项
            a[len++] = (int) sum;                            // 追加新项
            sum = sum * 2 - oldest;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        long best = 0;
        for (long N = 1; N <= 10000000L; N++) {
            if (isFibLike(N)) best = N;
        }
        System.out.print(best);
    }
}
