import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.ArrayList;
import java.util.List;

/**
 * 游园安排（1024）
 * 按「大写字母开头 + 若干小写字母」切名字，求字典序严格递增的最长子序列并输出。
 * O(n log n) LIS + 前驱数组回溯。
 */
public class Main {
    public static void main(String[] args) throws Exception {
        BufferedReader in = new BufferedReader(new InputStreamReader(System.in));
        String line = in.readLine();
        if (line == null) return;

        List<String> name = new ArrayList<>();
        int p = 0;
        while (p < line.length()) {
            int q = p + 1;
            while (q < line.length() && Character.isLowerCase(line.charAt(q))) q++;
            name.add(line.substring(p, q));
            p = q;
        }

        int n = name.size();
        int[] tail = new int[n];      // tail[k]：长度 k+1 的上升子序列末尾下标
        int[] from = new int[n];      // 前驱
        int len = 0;

        for (int i = 0; i < n; i++) {
            int lo = 0, hi = len;     // 二分找第一个 >= name[i] 的槽位
            while (lo < hi) {
                int mid = (lo + hi) >>> 1;
                if (name.get(tail[mid]).compareTo(name.get(i)) < 0) lo = mid + 1;
                else hi = mid;
            }
            from[i] = lo > 0 ? tail[lo - 1] : -1;
            tail[lo] = i;
            if (lo == len) len++;
        }

        List<String> seq = new ArrayList<>();
        for (int i = tail[len - 1]; i != -1; i = from[i]) seq.add(name.get(i));

        StringBuilder sb = new StringBuilder();
        for (int i = seq.size() - 1; i >= 0; i--) sb.append(seq.get(i));
        System.out.println(sb.toString());
    }
}
