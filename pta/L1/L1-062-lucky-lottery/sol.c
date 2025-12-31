#include <stdio.h>

int main(void)
{
    int n;
    char s[64];
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%63s", s) != 1) return 0;
        int front = (s[0] - '0') + (s[1] - '0') + (s[2] - '0');
        int back = (s[3] - '0') + (s[4] - '0') + (s[5] - '0');
        if (front == back)
            printf("You are lucky!\n");
        else
            printf("Wish you good luck.\n");
    }
    return 0;
}
