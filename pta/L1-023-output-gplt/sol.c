#include <stdio.h>

static char s[10005];

int main(void)
{
    if (!fgets(s, sizeof s, stdin))
        s[0] = '\0';

    int g = 0, p = 0, l = 0, t = 0;
    for (int i = 0; s[i]; i++) {
        if (s[i] == 'G' || s[i] == 'g')
            g++;
        else if (s[i] == 'P' || s[i] == 'p')
            p++;
        else if (s[i] == 'L' || s[i] == 'l')
            l++;
        else if (s[i] == 'T' || s[i] == 't')
            t++;
    }

    do {
        if (g > 0) putchar('G');
        g--;
        if (p > 0) putchar('P');
        p--;
        if (l > 0) putchar('L');
        l--;
        if (t > 0) putchar('T');
        t--;
    } while (g > 0 || p > 0 || l > 0 || t > 0);
    return 0;
}
