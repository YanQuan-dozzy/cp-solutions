#include <stdio.h>
#include <string.h>

static char a[100005];
static char b[100005];

int main(void)
{
    if (!fgets(a, sizeof a, stdin))
        a[0] = '\0';
    if (!fgets(b, sizeof b, stdin))
        b[0] = '\0';

    size_t la = strlen(a);
    while (la > 0 && (a[la - 1] == '\n' || a[la - 1] == '\r'))
        a[--la] = '\0';
    size_t lb = strlen(b);
    while (lb > 0 && (b[lb - 1] == '\n' || b[lb - 1] == '\r'))
        b[--lb] = '\0';

    int del[256] = {0};
    for (size_t i = 0; i < lb; i++)
        del[(unsigned char)b[i]] = 1;

    for (size_t i = 0; i < la; i++)
        if (!del[(unsigned char)a[i]])
            putchar(a[i]);
    putchar('\n');
    return 0;
}
