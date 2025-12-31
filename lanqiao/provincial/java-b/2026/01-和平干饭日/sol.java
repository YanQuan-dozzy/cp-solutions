// 蓝桥杯 2026 省赛 Java B 组 · A · 和平干饭日
// 算法：逐天递推「1..i 拼接数」对 26 的余数，统计余数为 0 的天数；复杂度 O(2026)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        // mult[len] = 10^len mod 26，用于把已有前缀左移 len 位
        int[] mult = {0, 10 % 26, 100 % 26, 1000 % 26, 10000 % 26};
        int cur = 0, ans = 0;
        for (int i = 1; i <= 2026; i++) {
            int len = Integer.toString(i).length();
            cur = (cur * mult[len] + i) % 26;
            if (cur == 0) ans++;
        }
        System.out.println(ans);
    }
}
