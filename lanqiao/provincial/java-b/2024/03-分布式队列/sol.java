// 蓝桥杯 2024 省赛 Java B 组 · C · 分布式队列
// 算法：只需记录主节点长度与每个副节点已同步的元素个数，可见数 = 各副节点已同步数的最小值；复杂度 O(操作数·N)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String line = br.readLine();
        if (line == null) return;
        int N = Integer.parseInt(line.trim());
        int[] synced = new int[N];     // synced[f]：f 号副节点已同步的元素个数
        long mainLen = 0;              // 主节点队列长度
        StringBuilder sb = new StringBuilder();
        while ((line = br.readLine()) != null) {
            line = line.trim();
            if (line.isEmpty()) continue;
            char c = line.charAt(0);
            if (c == 'a') {
                mainLen++;                                  // add：只影响主节点
            } else if (c == 's') {
                int f = Integer.parseInt(line.substring(5).trim());
                if (synced[f] < mainLen) synced[f]++;        // sync：该副节点同步下一个元素
            } else {
                long visible = mainLen;                     // query
                for (int f = 1; f < N; f++) visible = Math.min(visible, synced[f]);
                sb.append(visible).append('\n');
            }
        }
        System.out.print(sb);
    }
}
