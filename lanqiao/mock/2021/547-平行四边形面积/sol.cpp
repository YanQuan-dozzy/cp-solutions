#include <bits/stdc++.h>
using namespace std;
int main(){
    double l,h; scanf("%lf %lf",&l,&h);
    double s=l*h;
    if(fabs(s-round(s))<1e-9) printf("%.0f\n", s);
    else printf("%.1f\n", s);
    return 0;
}
