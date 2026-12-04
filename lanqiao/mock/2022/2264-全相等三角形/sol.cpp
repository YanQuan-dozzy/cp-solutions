#include <bits/stdc++.h>
using namespace std;
static char a[105][105];
int n, m;
int main(){
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; i++) scanf("%s", a[i]);
    long long ans = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) {
        char c = a[i][j];
        // 上左：直角顶点在右下，两直角边向上、向左
        for (int te1 = 1; i - te1 >= 0 && j - te1 >= 0; te1++) {
            bool jud = true;
            for (int te2 = 1; te2 <= te1 + 1 && jud; te2++)
                if (a[i + te2 - te1 - 1][j - te2 + 1] != c) jud = false;
            for (int te3 = te1; te3 >= 2 && jud; te3--)
                if (a[i - te3 + 1][j] != c || a[i][j - te3 + 1] != c) jud = false;
            if (jud) ans++;
        }
        // 下左：直角顶点在右上，两直角边向下、向左
        for (int te1 = 1; i + te1 < n && j - te1 >= 0; te1++) {
            bool jud = true;
            for (int te2 = 1; te2 <= te1 + 1 && jud; te2++)
                if (a[i - te2 + te1 + 1][j - te2 + 1] != c) jud = false;
            for (int te3 = te1; te3 >= 2 && jud; te3--)
                if (a[i + te3 - 1][j] != c || a[i][j - te3 + 1] != c) jud = false;
            if (jud) ans++;
        }
        // 上右：直角顶点在左下
        for (int te1 = 1; i - te1 >= 0 && j + te1 < m; te1++) {
            bool jud = true;
            for (int te2 = 1; te2 <= te1 + 1 && jud; te2++)
                if (a[i + te2 - te1 - 1][j + te2 - 1] != c) jud = false;
            for (int te3 = te1; te3 >= 2 && jud; te3--)
                if (a[i - te3 + 1][j] != c || a[i][j + te3 - 1] != c) jud = false;
            if (jud) ans++;
        }
        // 下右：直角顶点在左上
        for (int te1 = 1; i + te1 < n && j + te1 < m; te1++) {
            bool jud = true;
            for (int te2 = 1; te2 <= te1 + 1 && jud; te2++)
                if (a[i - te2 + te1 + 1][j + te2 - 1] != c) jud = false;
            for (int te3 = te1; te3 >= 2 && jud; te3--)
                if (a[i + te3 - 1][j] != c || a[i][j + te3 - 1] != c) jud = false;
            if (jud) ans++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
