// 蓝桥杯 2024 省赛 Java A 组 · B · 召唤数学精灵
// 与 2024 省赛研究生组 B 题同题。
// i>=10 时 100 | i!，只需 i(i+1)/2 ≡ 0 (mod 100) 即 i(i+1) ≡ 0 (mod 200)；
// gcd(i,i+1)=1 => 剩余类 i ≡ 0,24,175,199 (mod 200)，i=1、3 单独计入。
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        long N = 2024041331404202L;
        int[] res = {0, 24, 175, 199};
        long ans = 2;                      // i = 1, 3
        for (int r : res) {
            ans += (r == 0) ? N / 200 : (N - r) / 200 + 1;
        }
        System.out.println(ans);           // 40480826628086
    }
}
