/**
 * 平面分割（596）：20 个圆 + 20 条直线最多把平面分成多少块。
 * 圆每加一个，交点 2(i-1) 个，多出 2(i-1) 块；
 * 直线第 i 条（i>=2）与圆交 2*20 点、与前面直线交 i-1 点，多出 2*20+i 块。
 */
public class Main {
    public static void main(String[] args) {
        final int circles = 20;
        final int lines = 20;

        long parts = 2;                              // 第一个圆分出 2 块
        for (int i = 2; i <= circles; i++) {
            parts += 2L * (i - 1);
        }
        parts += 2L * circles;                       // 第一条直线
        for (int i = 2; i <= lines; i++) {
            parts += 2L * circles + i;
        }
        System.out.println(parts);
    }
}
