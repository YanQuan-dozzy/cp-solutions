// 蓝桥杯 2024 省赛 Java A 组 · C · 数字诗意
// 与 2024 省赛 C/C++ C 组 C 题同题：不能表示成至少两个连续正整数之和的数恰是 2 的幂。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken();
        int n = (int) in.nval;
        long bad = 0;
        for (int i = 0; i < n; ++i) {
            in.nextToken();
            long x = (long) in.nval;
            if ((x & (x - 1)) == 0) ++bad;   // 含 1
        }
        System.out.println(bad);
    }
}
