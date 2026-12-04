#include <bits/stdc++.h>
using namespace std;
int main(){
    string s="LANQIAO";
    int sum=0;
    for(int i=0;i<(int)s.size();i++)for(int j=i+1;j<(int)s.size();j++)
        sum += abs((s[i]-'A')-(s[j]-'A'));
    printf("%d\n", sum);
    return 0;
}
