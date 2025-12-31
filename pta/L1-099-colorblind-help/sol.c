#include <stdio.h>

int main(void) {
    int A, B;
    if (scanf("%d %d", &A, &B) != 2) return 0;
    if (B) {
        puts("-");
        if (A == 1) fputs("move", stdout);
        else fputs("stop", stdout);
    } else {
        if (A) {
            if (A == 2) {
                puts("-");
                fputs("stop", stdout);
            } else {
                puts("dudu");
                fputs("move", stdout);
            }
        } else {
            puts("biii");
            fputs("stop", stdout);
        }
    }
    return 0;
}
