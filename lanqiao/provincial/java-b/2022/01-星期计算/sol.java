// 蓝桥杯 2022 省赛 Java B 组 · A · 星期计算
// 算法：边乘边取模求 20^22 mod 7，再平移 6（星期六）得到星期编号；复杂度 O(22)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) throws Exception {
        int mod = 1;
        for (int i = 0; i < 22; i++) {
            mod = mod * 20 % 7;          // 20^22 mod 7
        }
        // 今天是星期六（编号 6），过 mod 天后是 6 + mod；超过 7 就折回 1
        int ans = (6 + mod - 1) % 7 + 1;
        System.out.println(ans);
    }
}
