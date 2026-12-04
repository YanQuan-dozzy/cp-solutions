#include <iostream>
using namespace std;
const int N = 110;
char a[N][N];
int main()
{
  int n,m;
  scanf("%d%d",&n,&m);
  for(int i = 0;i < n;i++) scanf("%s",&a[i]);
  int k,sum = 0;
  for(int i = 1;i < n-1;i++)
    for(int j = 1;j < m-1;j++)
    {
      k=1;
      while(a[i][j] == a[i-k][j-k] && a[i][j] == a[i+k][j+k] && a[i][j] == a[i-k][j+k] && a[i][j] == a[i+k][j-k])
      {
        sum++;
        k++;
      }
    }

  printf("%d",sum);
  return 0;
}
