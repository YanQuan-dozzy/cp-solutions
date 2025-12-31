#include <stdio.h>

static const char *words[10] = {
    "ling", "yi", "er", "san", "si", "wu", "liu", "qi", "ba", "jiu"
};

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    if (n < 0) {
        printf("fu ");
        n = -n;
    }

    char digit[12];
    int len = 0;
    if (n == 0)
        digit[len++] = 0;
    while (n > 0) {
        digit[len++] = n % 10;
        n /= 10;
    }
    for (int i = len - 1; i >= 0; i--) {
        if (i != len - 1)
            printf(" ");
        printf("%s", words[digit[i]]);
    }
    return 0;
}
