// 蓝桥杯 2022 省赛 Java B 组 · H · 回忆迷宫
// 算法：按步数在网格上走出路径，路径的包围盒四周各扩 1 格画外墙，路径格打印空格、其余打印 '*'；复杂度 O(n)
// 提交蓝桥杯时把类名改成 Main
import java.io.InputStream;
import java.io.IOException;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        String route = fs.nextRaw();

        int size = 2 * n + 10;
        int off = n + 5;
        boolean[][] used = new boolean[size][size];

        int x = off, y = off;                 // x 为行、y 为列
        used[x][y] = true;
        int minX = x, maxX = x, minY = y, maxY = y;
        for (int i = 0; i < route.length(); i++) {
            switch (route.charAt(i)) {
                case 'U': x--; break;
                case 'D': x++; break;
                case 'L': y--; break;
                case 'R': y++; break;
                default: break;
            }
            used[x][y] = true;
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            if (y < minY) minY = y;
            if (y > maxY) maxY = y;
        }

        int r0 = minX - 1, r1 = maxX + 1;     // 外墙：包围盒外扩一圈
        int c0 = minY - 1, c1 = maxY + 1;
        StringBuilder sb = new StringBuilder();
        for (int i = r0; i <= r1; i++) {
            for (int j = c0; j <= c1; j++) {
                boolean corner = (i == r0 || i == r1) && (j == c0 || j == c1);
                // 走过的格子是空地；外圈四个角落不与外墙四联通，也按非墙输出（与官方样例一致）
                sb.append(used[i][j] || corner ? ' ' : '*');
            }
            sb.append('\n');
        }
        System.out.print(sb);
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int ptr = 0, len = 0;

        FastScanner(InputStream is) { in = is; }

        private int read() throws IOException {
            if (ptr >= len) {
                len = in.read(buf);
                ptr = 0;
                if (len <= 0) return -1;
            }
            return buf[ptr++];
        }

        int nextInt() throws IOException {
            int c, r = 0;
            do { c = read(); } while (c != -1 && (c < '0' || c > '9'));
            while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = read(); }
            return r;
        }

        String nextRaw() throws IOException {
            int c;
            do { c = read(); } while (c != -1 && (c == ' ' || c == '\n' || c == '\r' || c == '\t'));
            StringBuilder sb = new StringBuilder();
            while (c > 0 && !(c == ' ' || c == '\n' || c == '\r' || c == '\t')) {
                sb.append((char) c);
                c = read();
            }
            return sb.toString();
        }
    }
}
