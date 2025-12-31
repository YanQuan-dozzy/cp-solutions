// 蓝桥杯 2024 省赛 Java B 组 · G · LITS 游戏
// 算法：预处理四种方块的全部合法摆放位置，用「候选最少优先」的 DFS 回溯找一组互不重叠的摆放；复杂度 O(T·4·摆放数·回溯)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static int n;
    static boolean[] one;
    static ArrayList<int[]>[] place;      // 每种方块的全部可实现摆放（4 个格子的编号）

    // 四种方块的全部旋转（不允许翻转）——偏移量按 (dr, dc) 成对给出，含锚点
    static final int[][][] SHAPES = {
        // L：4 个旋转
        {{0,0, 0,1, 0,2, 1,0}, {0,0, 0,1, 1,1, 2,1}, {0,2, 1,0, 1,1, 1,2}, {0,0, 1,0, 2,0, 2,1}},
        // I：2 个旋转
        {{0,0, 0,1, 0,2, 0,3}, {0,0, 1,0, 2,0, 3,0}},
        // T：4 个旋转
        {{0,0, 0,1, 0,2, 1,1}, {0,1, 1,0, 1,1, 1,2}, {0,0, 1,0, 2,0, 1,1}, {0,1, 1,0, 1,1, 2,1}},
        // S：2 个旋转
        {{0,1, 0,2, 1,0, 1,1}, {0,0, 1,0, 1,1, 2,1}}
    };

    @SuppressWarnings("unchecked")
    static void buildPlacements() {
        place = new ArrayList[4];
        for (int s = 0; s < 4; s++) {
            place[s] = new ArrayList<>();
            for (int[] off : SHAPES[s]) {
                int maxR = 0, maxC = 0;
                for (int t = 0; t < 8; t += 2) {
                    maxR = Math.max(maxR, off[t]);
                    maxC = Math.max(maxC, off[t + 1]);
                }
                for (int i = 0; i + maxR < n; i++) {
                    for (int j = 0; j + maxC < n; j++) {
                        int[] cells = new int[4];
                        boolean ok = true;
                        for (int t = 0; t < 8; t += 2) {
                            int r = i + off[t], c = j + off[t + 1];
                            if (!one[r * n + c]) { ok = false; break; }
                            cells[t / 2] = r * n + c;
                        }
                        if (ok) place[s].add(cells);
                    }
                }
            }
        }
    }

    // mask：还没放置的方块种类；返回是否可以全部放下
    static boolean dfs(int mask, boolean[] used, int free) {
        if (mask == 0) return true;
        int need = Integer.bitCount(mask) * 4;
        if (free < need) return false;
        int bestShape = -1, bestCnt = Integer.MAX_VALUE;
        ArrayList<int[]> bestCand = null;
        for (int s = 0; s < 4; s++) {
            if ((mask >> s & 1) == 0) continue;
            ArrayList<int[]> cand = new ArrayList<>();
            for (int[] p : place[s]) {
                boolean ok = true;
                for (int c : p) if (used[c]) { ok = false; break; }
                if (ok) cand.add(p);
            }
            if (cand.isEmpty()) return false;
            if (cand.size() < bestCnt) {
                bestCnt = cand.size();
                bestShape = s;
                bestCand = cand;
                if (bestCnt == 1) break;
            }
        }
        int nm = mask & ~(1 << bestShape);
        for (int[] p : bestCand) {
            for (int c : p) used[c] = true;
            if (dfs(nm, used, free - 4)) {
                for (int c : p) used[c] = false;
                return true;
            }
            for (int c : p) used[c] = false;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken();
        int T = (int) in.nval;
        StringBuilder sb = new StringBuilder();
        for (int tc = 0; tc < T; tc++) {
            in.nextToken();
            n = (int) in.nval;
            one = new boolean[n * n];
            int free = 0;
            for (int i = 0; i < n * n; i++) {
                in.nextToken();
                if (in.nval == 1) { one[i] = true; free++; }
            }
            boolean ans;
            if (free < 16 || n < 3) {
                ans = false;                       // 格子数不足 16 个，或图太小
            } else {
                buildPlacements();
                ans = dfs(15, new boolean[n * n], free);
            }
            sb.append(ans ? "Yes" : "No").append('\n');
        }
        System.out.print(sb);
    }
}
