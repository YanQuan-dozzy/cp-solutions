#include <stdio.h>
#include <string.h>

static char str[50000];

int main(void) {
    int N;
    char a;
    if (scanf("%d %c", &N, &a) != 2) return 0;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
    if (!fgets(str, sizeof str, stdin)) return 0;
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r'))
        str[--len] = '\0';

    if ((int)len >= N) {
        for (size_t i = len - (size_t)N; i < len; i++)
            putchar(str[i]);
    } else {
        for (int i = 0; i < N - (int)len; i++)
            putchar(a);
        printf("%s\n", str);
    }
    return 0;
}
