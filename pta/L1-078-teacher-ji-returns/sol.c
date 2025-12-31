#include <stdio.h>
#include <string.h>

int main(void)
{
    int n, m, ch;
    static char line[4096];
    if (scanf("%d %d", &n, &m) != 2) return 0;
    while ((ch = getchar()) != '\n' && ch != EOF) { }

    for (int i = 0; i < n; ++i) {
        if (!fgets(line, sizeof line, stdin)) break;
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = '\0';

        if (strstr(line, "qiandao") || strstr(line, "easy"))
            continue;

        if (m == 0) {
            printf("%s\n", line);
            return 0;
        }
        --m;
    }

    printf("Wo AK le\n");
    return 0;
}
