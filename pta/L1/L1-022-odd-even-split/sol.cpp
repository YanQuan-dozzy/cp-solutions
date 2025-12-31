#include<stdio.h>
int main()
{
    int N = 0;
    int n = 0;
    int j = 0;
    int s = 0;
    scanf("%d", &N);
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &n);
        if (n % 2 == 0)
        {
            s++;//偶数的个数
        }
        else {
            j++;//奇数的个数
        }
    }
    printf("%d %d", j, s);
    return 0;
}
