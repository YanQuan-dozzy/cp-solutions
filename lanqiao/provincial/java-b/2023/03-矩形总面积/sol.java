// 蓝桥杯 2023 省赛 Java B 组 · C · 矩形总面积
// 两块轴对齐矩形面积并 = 面积和 - 交叠面积（交叠用 max(0, min(x2,x4)-max(x1,x3)) 等算）。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        long[] v = new long[8];
        for (int i = 0; i < 8; ++i) { in.nextToken(); v[i] = (long) in.nval; }
        long x1 = v[0], y1 = v[1], x2 = v[2], y2 = v[3];
        long x3 = v[4], y3 = v[5], x4 = v[6], y4 = v[7];
        long s1 = (x2 - x1) * (y2 - y1);
        long s2 = (x4 - x3) * (y4 - y3);
        long ox = Math.max(0, Math.min(x2, x4) - Math.max(x1, x3));
        long oy = Math.max(0, Math.min(y2, y4) - Math.max(y1, y3));
        System.out.println(s1 + s2 - ox * oy);
    }
}
