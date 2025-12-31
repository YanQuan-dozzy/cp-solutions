#include<stdio.h>
int main()
{
    char n[1001];
    gets(n);
    int array[10] = {0};
    int sum = 0;
    int j = 0;
    while(n[j] != '\0')
    {
        
        if (n[j] != 0)
        {
           array[n[j] - '0']++;
        }
        j++;
        sum++;
    }
    for (int i = 0; i < 10; i++)
    {
        if (array[i] != 0)
        {
            printf("%d:%d\n",i,array[i]);
        }
    }
    
   
    return 0;
}
