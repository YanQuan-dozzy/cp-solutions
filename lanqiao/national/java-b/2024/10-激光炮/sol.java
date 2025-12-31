// 蓝桥杯 2024 国赛 Java B 组 · J · 激光炮
// 算法：设 t=(x+10^5)/(2·10^5)∈[0,1]，第 i 条线段高度 y_i(t)=(1-t)a_i+t·b_i。
//       竖直线段从 x 轴 (y=0) 遮到最高的那条激光，长度即 max_i y_i(t)；
//       max 条仿射函数是凸函数，三分查找其最小值，输出保留两位小数。
// 复杂度 O(n·迭代次数)；提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static long[] a, b;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        a = new long[n];
        b = new long[n];
        for (int i = 0; i < n; i++) {
            StringTokenizer st = new StringTokenizer(br.readLine());
            a[i] = Long.parseLong(st.nextToken());
            b[i] = Long.parseLong(st.nextToken());
        }

        double lo = 0, hi = 1;
        for (int it = 0; it < 100; it++) {
            double m1 = lo + (hi - lo) / 3;
            double m2 = hi - (hi - lo) / 3;
            if (f(m1) <= f(m2)) hi = m2;
            else lo = m1;
        }
        System.out.printf("%.2f%n", f((lo + hi) / 2));
    }

    // 横坐标参数为 t 时，所有激光中的最高高度（即所需竖直线段长度）
    static double f(double t) {
        double mx = 0;
        for (int i = 0; i < a.length; i++) {
            double y = (1 - t) * a[i] + t * b[i];
            if (y > mx) mx = y;
        }
        return mx;
    }
}
