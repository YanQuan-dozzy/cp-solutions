#include<stdio.h>
int main()
{
    int i, n, m;
    scanf("%d %d", &n, &m);
    for ( i = 0; i < n; i++)
    {
        float price;
        scanf("%f", &price);
        if (price < m)
        {
            printf("On Sale! %.1f\n", price);
        }
    }
    return 0;
}
