// 蓝桥杯 2024 国赛 Java A 组 · E · 修改数位
// 洛谷 P12289  https://www.luogu.com.cn/problem/P12289
// 算法：窗口长度固定 10，滑动时用计数数组维护窗口内数字的个数；
//       窗口内的最小代价 = 把窗口数字升序后与 0..9 一一对应（排序匹配最优）；
//       窗口落在首位时额外枚举首位改成 1..9，剩下 9 位再排序匹配；复杂度 O(10n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.InputStreamReader;

public class sol {

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String s = br.readLine().trim();
        int n = s.length();
        int[] d = new int[n];
        for (int i = 0; i < n; i++) d[i] = s.charAt(i) - '0';

        int[] cnt = new int[10];
        for (int i = 0; i < 10; i++) cnt[d[i]]++;

        long best = Long.MAX_VALUE;
        for (int i = 0; i + 10 <= n; i++) {
            if (i > 0) { cnt[d[i - 1]]--; cnt[d[i + 9]]++; }
            long c = (i == 0) ? costLeading(d[0], cnt) : cost(cnt);
            if (c < best) best = c;
        }
        System.out.println(best);
    }

    // 无前导零限制：排序后与 0..9 顺次匹配
    static long cost(int[] cnt) {
        long c = 0;
        int pos = 0;
        for (int dig = 0; dig < 10; dig++)
            for (int k = 0; k < cnt[dig]; k++) { c += Math.abs(dig - pos); pos++; }
        return c;
    }

    // 窗口在最高位：首位不能是 0，枚举首位目标 q，剩下 9 位按升序匹配
    static long costLeading(int first, int[] cnt) {
        int[] c2 = cnt.clone();
        c2[first]--;                                  // 首位已经用掉一个 first
        long best = Long.MAX_VALUE;
        for (int q = 1; q <= 9; q++) {
            long c = Math.abs(first - q);
            int dig = 0, left = c2[0];
            for (int target = 0; target < 10; target++) {
                if (target == q) continue;
                while (left == 0) { dig++; left = c2[dig]; }
                c += Math.abs(dig - target);
                left--;
            }
            if (c < best) best = c;
        }
        return best;
    }
}
