// 蓝桥杯 2024 国赛 Java B 组 · A · 七边形
// 算法：相邻两项之差为 6, 11, 16, ...（公差为 5 的等差数列），即正七边形数列
//       第 n 项公式 a_n = n(5n-3)/2；O(1) 直接计算
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        long n = 20240601L;
        long ans = n * (5 * n - 3) / 2;
        System.out.println(ans);
    }
}
