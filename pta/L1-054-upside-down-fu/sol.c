#include <stdio.h>

static char a[105][105];

int main(void) {
    int n;
    char c;
    if (scanf("%c %d", &c, &n) != 2) return 0;
    getchar(); /* 吃掉第一行残留的换行 */

    int ch;
    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < n) {
            ch = getchar();
            if (ch == EOF) break;
            a[i][j++] = (char)ch;
        }
        /* 行尾换行（原实现用 getchar 吃掉） */
        if (ch != EOF) getchar();
        while (j < n) a[i][j++] = ' ';
    }

    int d = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] != a[n - 1 - i][n - 1 - j])
                d = 1;

    if (d == 0)
        printf("bu yong dao le\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (a[n - 1 - i][n - 1 - j] != ' ')
                printf("%c", c);
            else
                printf(" ");
        }
        printf("\n");
    }
    return 0;
}
