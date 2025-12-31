// 蓝桥杯 2025 国赛 Java B 组 · H · 弹跳鞋
// 算法：充能 x 次弹跳距离依次为 x,x-1,...,1，总路程 S=x(x+1)/2；每次方向可正可反，
//       能停在 L 当且仅当 S≥L 且 S 与 L 同奇偶（正负号之差为偶数）。
//       二分找最小的 x 使 S≥L，再向上调到与 L 同奇偶。
// 复杂度 O(log L)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;

public class sol {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        long L = Long.parseLong(br.readLine().trim());

        long lo = 1, hi = 2_000_000_000L;
        while (lo < hi) {
            long mid = (lo + hi) / 2;
            if (mid * (mid + 1) / 2 >= L) hi = mid;
            else lo = mid + 1;
        }
        // 调整到 S 与 L 同奇偶
        while (((lo * (lo + 1) / 2 - L) & 1) != 0) lo++;
        System.out.println(lo);
    }
}
