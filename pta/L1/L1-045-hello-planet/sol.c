#include <stdio.h>

int main(void) {
    char s[16];
    if (scanf("%15s", s) != 1) return 0;
    printf("Hello %s\n", s);
    return 0;
}
