// 蓝桥杯 2023 省赛 Java B 组 · F · 买二赠一
// 贪心（Dotcpp 3175 题解做法）：价格升序；从最贵的开始，每买两件，就免费拿「剩下物品中
// 价格不超过这两件里较便宜者一半」的最贵一件。二分/有序表找这件赠品。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken();
        int n = (int) in.nval;
        int[] a = new int[n + 1];
        for (int i = 1; i <= n; ++i) { in.nextToken(); a[i] = (int) in.nval; }
        Arrays.sort(a, 1, n + 1);
        // 用 TreeMap 维护未被买/赠的价格
        TreeMap<Integer, Integer> mp = new TreeMap<>();
        for (int i = 1; i <= n; ++i) mp.merge(a[i], 1, Integer::sum);

        long ans = 0;
        int bought = 0;
        while (!mp.isEmpty()) {
            int price = mp.lastKey();                 // 当前最贵的
            remove(mp, price, 1);
            ans += price;
            ++bought;
            if (bought == 2) {
                bought = 0;
                Integer free = mp.floorKey(price / 2); // 赠品：不超过较便宜者的一半
                if (free != null) remove(mp, free, 1);
            }
        }
        System.out.println(ans);
    }

    static void remove(TreeMap<Integer, Integer> mp, int key, int cnt) {
        Integer cur = mp.get(key);
        if (cur == null) return;
        if (cur <= cnt) mp.remove(key);
        else mp.put(key, cur - cnt);
    }
}
