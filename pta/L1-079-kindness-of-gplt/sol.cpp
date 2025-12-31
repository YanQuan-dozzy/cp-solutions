#include<stdio.h>
int arr[1000005];   // 4 MB，放到全局避免 Windows 栈溢出

int main()
{
    int N, i, j, score, max = 0, min = 1000000;
    scanf("%d", &N);
    for (i = 0; i < N; i++)
    {
        scanf("%d", &score);
        if (score > max)
            max = score;
        if (score < min)
            min = score;
        arr[score]++;
    }
    printf("%d %d\n%d %d\n", min, arr[min], max, arr[max]);
    return 0;
}
