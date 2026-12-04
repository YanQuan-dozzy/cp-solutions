#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INF 1000000000

int n;
char **a;

int get(int x, int y) {
    if (x < 0 || x >= n || y < 0 || y >= n) return -1;
    return a[x][y] - '0';
}

int getin(int x, int y) {
    int t = get(x, y);
    return t != -1 ? t : INF;
}

int getout(int x, int y) {
    int t = get(x, y);
    return t != -1 ? t : 1;
}

int solve(int x, int y) {
    int sum = get(x, y);
    int mxm = 0;

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    for (int k = 0; k < 4; k++) {
        int t = getin(x + dx[k], y + dy[k]);
        sum += t;
        if (t > mxm) mxm = t;
    }

    int flg = 1;
    for (int i = -2; i <= 2; i++) {
        for (int j = -2; j <= 2; j++) {
            int d = abs(i) + abs(j);
            if (d > 1 && d < 4) {
                if (!getout(x + i, y + j)) {
                    flg = 0;
                }
            }
        }
    }

    int v = sum - mxm - 1;
    if (v < 0) v = 0;
    return v + flg;
}

int main() {
    int T;
    scanf("%d", &T);

    while (T--) {
        scanf("%d", &n);
        a = (char **)malloc(sizeof(char *) * n);
        for (int i = 0; i < n; i++) {
            a[i] = (char *)malloc(n + 5);
            scanf("%s", a[i]);
        }

        int total = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                total += (a[i][j] == '1');

        int ans = INF;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                int v = solve(i, j);
                if (v < ans) ans = v;
            }

        printf("%d\n", total - ans);

        for (int i = 0; i < n; i++) free(a[i]);
        free(a);
    }
    return 0;
}
