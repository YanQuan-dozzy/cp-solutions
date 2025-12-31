#include <stdio.h>

int main(void)
{
    static char s[1005];
    if (!fgets(s, sizeof s, stdin))
        s[0] = '\0';

    int cnt[10] = {0};
    for (int i = 0; s[i] && s[i] != '\n'; i++)
        if (s[i] >= '0' && s[i] <= '9')
            cnt[s[i] - '0']++;

    for (int i = 0; i < 10; i++)
        if (cnt[i])
            printf("%d:%d\n", i, cnt[i]);
    return 0;
}
