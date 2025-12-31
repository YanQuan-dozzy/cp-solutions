#include<stdio.h>
int main(){
    int n;
    char c;
    scanf("%c %d",&c,&n);
    getchar();
    char a[105][105];
    int i,j;
    for(i=0;i<n;i++){
        for(j=0;j<n;j++){
            scanf("%c",&a[i][j]);
        }
        getchar();
    }
    int d=0;
    for(i=0;i<n;i++){
        for(j=0;j<n;j++){
            if(a[i][j]!=a[n-1-i][n-1-j]){
                d=1;
            }
        }
    }
    if(d==0)
        printf("bu yong dao le\n");
    for(i=0;i<n;i++){
        for(j=0;j<n;j++){
            if(a[n-1-i][n-1-j]!=' ')
                printf("%c",c);
            else
                printf(" ");
        }
        printf("\n");
    }
    return 0;
}
