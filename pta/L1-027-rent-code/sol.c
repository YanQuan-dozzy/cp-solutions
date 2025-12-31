#include <stdio.h>
#include <string.h>

static char s[128];

int main(void)
{
    if (scanf("%s", s) != 1)
        return 0;

    int seen[10] = {0};
    for (int i = 0; s[i]; i++)
        seen[s[i] - '0'] = 1;

    int arr[10], n = 0;
    for (int d = 9; d >= 0; d--)
        if (seen[d])
            arr[n++] = d;

    int pos[10];
    for (int i = 0; i < n; i++)
        pos[arr[i]] = i;

    printf("int[] arr = new int[]{");
    for (int i = 0; i < n; i++)
        printf("%s%d", i ? "," : "", arr[i]);
    printf("};\n");

    printf("int[] index = new int[]{");
    for (int i = 0; s[i]; i++)
        printf("%s%d", i ? "," : "", pos[s[i] - '0']);
    printf("};\n");
    return 0;
}
