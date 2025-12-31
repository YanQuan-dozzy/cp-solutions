// 蓝桥杯 2024 国赛 Java B 组 · K · 房屋建造
// 算法：N,K≤8。先枚举出空地上所有大小 ≤K 的连通块（位集掩码），按大小分组；
//       再枚举两个不相交、且互不相邻的连通块 A、B，使 |A|+|B|=K，即构成两个房屋。
//       每对无序方案被双向各计一次，最后除以 2。
// 复杂度：与大小 ≤K 的连通块数量相关，N,K≤8 可接受；提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static int m, K;
    static long[] nbr;          // 每个空格相邻空格的位集
    static List<Long>[] bySize;
    static HashSet<Long> seen = new HashSet<>();

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int N = Integer.parseInt(st.nextToken());
        K = Integer.parseInt(st.nextToken());

        int[][] id = new int[N][N];
        for (int[] row : id) Arrays.fill(row, -1);
        m = 0;
        for (int r = 0; r < N; r++) {
            String line = br.readLine().trim();
            for (int c = 0; c < N; c++) {
                if (line.charAt(c) == '.') id[r][c] = m++;
            }
        }

        if (m < K) {
            System.out.println(0);
            return;
        }

        nbr = new long[m];
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                if (id[r][c] < 0) continue;
                long mask = 0;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < N && nc >= 0 && nc < N && id[nr][nc] >= 0) {
                        mask |= 1L << id[nr][nc];
                    }
                }
                nbr[id[r][c]] = mask;
            }
        }

        bySize = new List[K + 1];
        for (int s = 0; s <= K; s++) bySize[s] = new ArrayList<>();

        // 以每个空格为最小编号种子，增长出所有包含它的连通块
        for (int seed = 0; seed < m; seed++) {
            grow(1L << seed, seed);
        }

        long total = 0;
        for (int s = 1; s < K; s++) {
            for (long A : bySize[s]) {
                long adjA = neighborUnion(A);
                for (long B : bySize[K - s]) {
                    if ((A & B) == 0 && (adjA & B) == 0) total++;
                }
            }
        }
        System.out.println(total / 2);
    }

    // 从掩码 mask 继续扩展连通块；seed 是块内最小编号
    static void grow(long mask, int seed) {
        if (!seen.add(mask)) return;
        int pc = Long.bitCount(mask);
        if (pc > K) return;
        bySize[pc].add(mask);
        if (pc == K) return;

        long boundary = neighborUnion(mask) & ~mask;
        while (boundary != 0) {
            int b = Long.numberOfTrailingZeros(boundary);
            boundary &= boundary - 1;
            if (b > seed) grow(mask | (1L << b), seed);
        }
    }

    // 掩码内所有格子的相邻空格并集
    static long neighborUnion(long mask) {
        long res = 0;
        while (mask != 0) {
            int i = Long.numberOfTrailingZeros(mask);
            mask &= mask - 1;
            res |= nbr[i];
        }
        return res;
    }
}
