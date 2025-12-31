// 蓝桥杯 2023 国赛 Java B 组 · J · 数和游戏
// 洛谷 P12224  https://www.luogu.com.cn/problem/P12224
// 思路：类数和（Kakuro）回溯。先把棋盘上水平/垂直连续白格各自归为一个条目，
// 条目带目标和（灰格 B=右方条目，A=下方条目），同一条目内数字 1..9 不重复。
// 逐格填数，用位掩码记录条目已用数字，剩余和/剩余个数做可行性剪枝；
// 每次选候选数字最少的未填格（MRV）。题目保证唯一解。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static int M, N;
    static boolean[][] isGray;
    static int[][] ga, gb;            // 灰格 A（下方条目和）、B（右方条目和）
    static List<List<Integer>> hEntries = new ArrayList<>();  // 水平条目
    static List<List<Integer>> vEntries = new ArrayList<>(); // 垂直条目
    static int[] hId, vId;            // 每个白格所属水平/垂直条目编号
    static int[] val;                 // 白格填数，-1 未填

    // 条目状态
    static int[] eTarget, eMask, eRemSum, eRemCnt;
    static List<List<Integer>> eCells;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        M = Integer.parseInt(st.nextToken());
        N = Integer.parseInt(st.nextToken());

        // 读入整盘（按 token 队列消费，白格 1 个 token，灰格 3 个 token）
        List<String> tokens = new ArrayList<>();
        for (int r = 0; r < M; r++) {
            StringTokenizer row = new StringTokenizer(br.readLine());
            while (row.hasMoreTokens()) tokens.add(row.nextToken());
        }
        int ptr = 0;
        isGray = new boolean[M][N];
        ga = new int[M][N];
        gb = new int[M][N];
        int[][] cellId = new int[M][N];
        for (int[] row : cellId) Arrays.fill(row, -1);

        int white = 0;
        for (int r = 0; r < M; r++) {
            for (int c = 0; c < N; c++) {
                int t = Integer.parseInt(tokens.get(ptr++));
                if (t == 1) {
                    isGray[r][c] = false;
                    cellId[r][c] = white++;
                } else {
                    isGray[r][c] = true;
                    ga[r][c] = Integer.parseInt(tokens.get(ptr++));
                    gb[r][c] = Integer.parseInt(tokens.get(ptr++));
                    cellId[r][c] = -1;
                }
            }
        }

        val = new int[white];
        Arrays.fill(val, -1);
        hId = new int[white];
        vId = new int[white];
        Arrays.fill(hId, -1);
        Arrays.fill(vId, -1);
        eCells = new ArrayList<>();

        buildHorizontal(cellId);
        buildVertical(cellId);
        initEntryState();

        dfs();

        // 输出棋盘
        StringBuilder out = new StringBuilder();
        for (int r = 0; r < M; r++) {
            for (int c = 0; c < N; c++) {
                if (c > 0) out.append(' ');
                if (isGray[r][c]) out.append('_');
                else out.append(val[cellId[r][c]]);
            }
            out.append('\n');
        }
        System.out.print(out);
    }

    /** 水平条目：每行连续白格，线索取左侧灰格的 B */
    static void buildHorizontal(int[][] cellId) {
        for (int r = 0; r < M; r++) {
            int c = 0;
            while (c < N) {
                if (isGray[r][c]) { c++; continue; }
                int start = c;
                List<Integer> cells = new ArrayList<>();
                while (c < N && !isGray[r][c]) { cells.add(cellId[r][c]); c++; }
                int target = (start > 0 && isGray[r][start - 1]) ? gb[r][start - 1] : -1;
                int eid = eCells.size();
                eCells.add(cells);
                hEntries.add(cells);
                for (int x : cells) hId[x] = eid;
                // 条目 target 暂存到 eTarget，后面统一初始化
                eTargetAdd(target);
            }
        }
    }

    /** 垂直条目：每列连续白格，线索取上方灰格的 A */
    static void buildVertical(int[][] cellId) {
        for (int c = 0; c < N; c++) {
            int r = 0;
            while (r < M) {
                if (isGray[r][c]) { r++; continue; }
                int start = r;
                List<Integer> cells = new ArrayList<>();
                while (r < M && !isGray[r][c]) { cells.add(cellId[r][c]); r++; }
                int target = (start > 0 && isGray[start - 1][c]) ? ga[start - 1][c] : -1;
                int eid = eCells.size();
                eCells.add(cells);
                vEntries.add(cells);
                for (int x : cells) vId[x] = eid;
                eTargetAdd(target);
            }
        }
    }

    static List<Integer> targetQueue = new ArrayList<>();
    static void eTargetAdd(int t) { targetQueue.add(t); }

    static void initEntryState() {
        int E = eCells.size();
        eTarget = new int[E];
        eMask = new int[E];
        eRemSum = new int[E];
        eRemCnt = new int[E];
        for (int i = 0; i < E; i++) {
            eTarget[i] = targetQueue.get(i);
            eRemSum[i] = eTarget[i];
            eRemCnt[i] = eCells.get(i).size();
        }
    }

    static boolean dfs() {
        // MRV：选可行数字最少的未填格
        int pick = -1, bestCnt = Integer.MAX_VALUE;
        List<Integer> candPick = null;
        for (int x = 0; x < val.length; x++) {
            if (val[x] != -1) continue;
            List<Integer> cand = feasible(x);
            if (cand.isEmpty()) return false;
            if (cand.size() < bestCnt) { bestCnt = cand.size(); pick = x; candPick = cand; if (bestCnt == 1) break; }
        }
        if (pick == -1) return true; // 全部填完

        int he = hId[pick], ve = vId[pick];
        for (int d : candPick) {
            val[pick] = d;
            eMask[he] |= 1 << d; eRemSum[he] -= d; eRemCnt[he]--;
            eMask[ve] |= 1 << d; eRemSum[ve] -= d; eRemCnt[ve]--;
            if (dfs()) return true;
            eMask[he] &= ~(1 << d); eRemSum[he] += d; eRemCnt[he]++;
            eMask[ve] &= ~(1 << d); eRemSum[ve] += d; eRemCnt[ve]++;
            val[pick] = -1;
        }
        return false;
    }

    /** 格子 x 当前可填的数字列表 */
    static List<Integer> feasible(int x) {
        int he = hId[x], ve = vId[x];
        List<Integer> res = new ArrayList<>();
        for (int d = 1; d <= 9; d++) {
            if ((eMask[he] & (1 << d)) != 0) continue;
            if ((eMask[ve] & (1 << d)) != 0) continue;
            if (!entryFeasible(he, d)) continue;
            if (!entryFeasible(ve, d)) continue;
            res.add(d);
        }
        return res;
    }

    /** 假设在条目 e 中填入 d，该条目剩余部分是否还能凑出 */
    static boolean entryFeasible(int e, int d) {
        int cnt = eRemCnt[e] - 1;
        int sum = eRemSum[e] - d;
        if (eTarget[e] < 0) return true; // 无和约束，只看不重复
        if (cnt == 0) return sum == 0;
        int mask = eMask[e] | (1 << d);
        return possible(mask, cnt, sum);
    }

    /** 判断可用数字（1..9 中不在 mask）能否选出 cnt 个不同数字凑出 sum */
    static boolean possible(int mask, int cnt, int sum) {
        List<Integer> avail = new ArrayList<>();
        for (int d = 1; d <= 9; d++) if ((mask & (1 << d)) == 0) avail.add(d);
        if (avail.size() < cnt) return false;
        int minSum = cnt * (cnt + 1) / 2;
        int maxSum = cnt * (19 - cnt) / 2;
        if (sum < minSum || sum > maxSum) return false;
        return subset(avail, 0, cnt, sum);
    }

    static boolean subset(List<Integer> avail, int start, int cnt, int sum) {
        if (cnt == 0) return sum == 0;
        for (int i = start; i <= avail.size() - cnt; i++) {
            int d = avail.get(i);
            if (d > sum) break;
            if (subset(avail, i + 1, cnt - 1, sum - d)) return true;
        }
        return false;
    }
}
