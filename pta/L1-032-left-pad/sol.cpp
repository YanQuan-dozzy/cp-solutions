#include<stdio.h>
#include<string.h>
int main()
{
    int N,len;
    char str[50000], a;
    scanf("%d %c", &N, &a);
    getchar();
    gets(str);
    len = strlen(str);
    if (len >= N)
    {
        for (int i = len - N; i < len; i++)
        {
            printf("%c", str[i]);
        }
    }
    else
    {
        for (int i = 0; i < N - len; i++)
        {
            printf("%c", a);
        }
        printf("%s\n", str);
    }
    return 0;
}
