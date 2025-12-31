// 蓝桥杯 2025 省赛 Java A 组 · A · 数位倍数
// 算法：枚举 1..202504 求各位数字之和，统计是 5 的倍数的个数；复杂度 O(n log n)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        long ans = 0;
        for (int x = 1; x <= 202504; ++x) {
            int s = 0;
            for (int t = x; t > 0; t /= 10) s += t % 10;
            if (s % 5 == 0) ++ans;
        }
        System.out.println(ans);   // 40500
    }
}
