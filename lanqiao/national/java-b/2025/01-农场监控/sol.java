// 蓝桥杯 2025 国赛 Java B 组 · A · 农场监控
// 算法：2026×2026 个顶点中，任选两条竖直网格线、两条水平网格线即可唯一确定一个轴对齐矩形，方案数 C(2026,2)^2
// 复杂度 O(1)；提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        long c = 2026L * 2025 / 2;   // C(2026, 2)
        System.out.println(c * c);
    }
}
