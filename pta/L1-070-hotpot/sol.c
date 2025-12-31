#include <stdio.h>
#include <string.h>

int main(void)
{
    static char line[4096];
    const char *key = "chi1 huo3 guo1";
    size_t klen = strlen(key);

    int total = 0, count = 0, first = -1;

    while (fgets(line, sizeof line, stdin)) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = '\0';

        if (strcmp(line, ".") == 0) break;

        total++;
        if (strstr(line, key) != NULL) {
            count++;
            if (first == -1) first = total;
        }
    }

    printf("%d\n", total);
    if (count == 0)
        printf("-_-#\n");
    else
        printf("%d %d\n", first, count);
    (void)klen;
    return 0;
}
