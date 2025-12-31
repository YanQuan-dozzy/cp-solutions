// 蓝桥杯 2026 省赛 Java B 组 · B · 干涉条纹
// 算法：枚举平方数 S=k^2，按 a 的取值范围分三段等差/线性计数后求和；复杂度 O(sqrt(A+B))
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        final long A = 20269876543210L;   // a 的上界
        final long B = 20260123456789L;   // b 的上界
        final long MOD = 998244353L;
        final long total = A + B;

        long ans = 0;
        for (long k = 0; k * k <= total; k++) {
            long s = k * k;
            long cnt;
            if (s <= B) {
                // 0 <= a <= s <= B，b = s - a 自动合法
                cnt = s + 1;
            } else if (s <= A) {
                // b 可以取满 [0, B]，a = s - b 仍 <= A
                cnt = B + 1;
            } else {
                // a <= A 且 b <= B，夹在中间
                cnt = total - s + 1;
            }
            ans = (ans + cnt % MOD) % MOD;
        }
        System.out.println(ans);
    }
}
