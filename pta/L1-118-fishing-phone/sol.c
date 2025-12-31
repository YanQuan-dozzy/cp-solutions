#include <stdio.h>

int main(void) {
    char line[8192];
    for (int i = 0; i < 11; ++i) {
        if (fgets(line, sizeof(line), stdin) == NULL) line[0] = '\0';
        int c = 0;
        for (char *p = line; *p; ++p) if (*p == 'm') ++c;
        printf("%d", c);
    }
    putchar('\n');
    return 0;
}
