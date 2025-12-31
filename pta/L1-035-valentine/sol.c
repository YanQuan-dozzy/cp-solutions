#include <stdio.h>

static char name[15][11];

int main(void) {
    int i;
    for (i = 1; i < 15; i++) {
        if (scanf("%10s", name[i]) != 1) break;
        if (name[i][0] == '.') break;
    }
    if (i - 1 < 2)
        printf("Momo... No one is for you ...");
    else if (i - 1 < 14)
        printf("%s is the only one for you...", name[2]);
    else
        printf("%s and %s are inviting you to dinner...", name[2], name[14]);
    return 0;
}
