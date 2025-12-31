// 蓝桥杯 2023 国赛 Java A 组 · E · 躲炮弹
// 组别：Java A 组
// 洛谷 P12235  https://www.luogu.com.cn/problem/P12235
// 提交蓝桥杯时把类名改成 Main
//
// 思路：设人物最终与炮塔的距离为 d（d ≥ 1）。炮塔取 x ∈ [L,R] 时任一颗炮弹落点都是 x 的倍数，
//      要"保证"躲过，就必须让 d 不是任何 x ∈ [L,R] 的倍数，即 d 没有落在 [L,R] 里的约数。
//      于是答案 = min |d - n|，取遍所有"无 [L,R] 约数"的 d。
//      d ≤ L-1 时必然安全（约数都 < L），所以答案 ≤ n-1；从小到大枚举 |d-n| = 0,1,2,… 逐个判定即可。
//      判定 d 是否有 [L,R] 内的约数：只需枚举 i ≤ √d 这一半的约数对 (i, d/i)，不会漏、也不用扫 [L,R]。
// 复杂度：O(找到答案前枚举的候选数 × √n)，实测毫秒级。
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String[] s = br.readLine().trim().split("\\s+");
        long n = Long.parseLong(s[0]), L = Long.parseLong(s[1]), R = Long.parseLong(s[2]);

        for (long delta = 0; ; delta++) {
            long up = n + delta;
            if (safe(up, L, R)) {                 // 距离变大
                System.out.println(delta);
                return;
            }
            long down = n - delta;
            if (down >= 1 && safe(down, L, R)) {  // 距离变小，但不能到 0 或负数
                System.out.println(delta);
                return;
            }
        }
    }

    /** d 是否没有落在 [L,R] 里的约数（等价于没有任何 x ∈ [L,R] 整除 d） */
    static boolean safe(long d, long L, long R) {
        if (d >= L && d <= R) return false;        // x = d 本身就在炮塔射程里
        for (long i = 2; i * i <= d; i++) {        // 枚举小的那一半约数
            if (d % i == 0) {
                long j = d / i;
                if ((i >= L && i <= R) || (j >= L && j <= R)) return false;
            }
            if (i >= L && i > d / i) break;        // 再往后 i 只会更大，没必要继续
        }
        return true;
    }
}
