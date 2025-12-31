#include <stdio.h>
#include <stdlib.h>

/* 1027: 反转 [i..j] 只翻段内逆序对，O(n²) 预处理后 O(1) 出答案 */

static int a[1005];
static int inv[1005][1005];

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);

    long long total = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (a[i] > a[j]) ++total;

    for (int j = 0; j < n; ++j) {
        int c = 0;
        static int col[1005];
        for (int i = j - 1; i >= 0; --i) {
            if (a[i] > a[j]) ++c;
            col[i] = c;
        }
        for (int i = 0; i < j; ++i)
            inv[i][j] = (i + 1 <= j - 1 ? inv[i][j - 1] : 0) + col[i];
    }

    int first = 1;
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            int len = j - i + 1;
            long long inside = inv[i][j];
            long long ans = total - inside + ((long long)len * (len - 1) / 2 - inside);
            printf(first ? "%lld" : " %lld", ans);
            first = 0;
        }
    printf("\n");
    return 0;
}
