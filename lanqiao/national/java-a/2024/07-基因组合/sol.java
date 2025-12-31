// 蓝桥杯 2024 国赛 Java A 组 · G · 基因组合
// 洛谷 P12290  https://www.luogu.com.cn/problem/P12290
// 题意：两人先后各选一个基因做异或。先手激进(最大化)、后手稳健(最小化)。
//       输出：小蓝先选时的最大异或值 max_i min_{j≠i}(a_i⊕a_j)；
//             小桥先选时的最小异或值 min_i max_{j≠i}(a_i⊕a_j)。
// 算法：最小异或伙伴 → 排序后只看前驱/后继；最大异或伙伴 → 01 字典树按位贪心。
// 复杂度 O(n · 30)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.Arrays;
import java.util.StringTokenizer;

public class sol {

    static class Trie {
        int[][] ch = new int[2][];
        int size = 1;

        Trie(int n) {
            int cap = n * 31 + 1;
            ch[0] = new int[cap];
            ch[1] = new int[cap];
        }

        void insert(int x) {
            int u = 0;
            for (int b = 29; b >= 0; b--) {
                int bit = (x >> b) & 1;
                if (ch[bit][u] == 0) ch[bit][u] = size++;
                u = ch[bit][u];
            }
        }

        int maxXor(int x) {
            int u = 0, ans = 0;
            for (int b = 29; b >= 0; b--) {
                int bit = (x >> b) & 1;
                int want = 1 - bit;
                if (ch[want][u] != 0) {
                    ans |= (1 << b);
                    u = ch[want][u];
                } else {
                    u = ch[bit][u];
                }
            }
            return ans;
        }
    }

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        StringTokenizer st = new StringTokenizer(br.readLine());
        int[] a = new int[n];
        for (int i = 0; i < n; i++) a[i] = Integer.parseInt(st.nextToken());

        int[] sorted = a.clone();
        Arrays.sort(sorted);

        Trie trie = new Trie(n);
        for (int x : a) trie.insert(x);

        int ans1 = Integer.MIN_VALUE;  // max_i minXor
        int ans2 = Integer.MAX_VALUE;  // min_i maxXor

        for (int i = 0; i < n; i++) {
            int x = a[i];
            int pos = Arrays.binarySearch(sorted, x);
            if (pos < 0) pos = -pos - 1;

            int minXor = Integer.MAX_VALUE;
            if (pos > 0) minXor = Math.min(minXor, x ^ sorted[pos - 1]);
            if (pos + 1 < n) minXor = Math.min(minXor, x ^ sorted[pos + 1]);

            int maxXor = trie.maxXor(x);

            ans1 = Math.max(ans1, minXor);
            ans2 = Math.min(ans2, maxXor);
        }

        System.out.println(ans1 + " " + ans2);
    }
}
