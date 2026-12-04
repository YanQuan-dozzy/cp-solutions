#include <bits/stdc++.h>
using namespace std;
int sideCnt(int x[3],int y[3],int w[3],int h[3]){
    vector<int> X,Y;
    for(int i=0;i<3;i++){ X.push_back(x[i]); X.push_back(x[i]+w[i]); Y.push_back(y[i]); Y.push_back(y[i]+h[i]); }
    sort(X.begin(),X.end()); X.erase(unique(X.begin(),X.end()),X.end());
    sort(Y.begin(),Y.end()); Y.erase(unique(Y.begin(),Y.end()),Y.end());
    int nx=X.size()-1, ny=Y.size()-1;
    vector<vector<char>> cov(ny, vector<char>(nx,0));
    for(int j=0;j<nx;j++)for(int i=0;i<ny;i++){
        int c2x=X[j]+X[j+1], c2y=Y[i]+Y[i+1];   // 中心的两倍
        for(int k=0;k<3;k++){
            if(2*x[k]<c2x && c2x<2*(x[k]+w[k]) && 2*y[k]<c2y && c2y<2*(y[k]+h[k])){ cov[i][j]=1; break; }
        }
    }
    int sides=0;
    // 横向边界
    for(int i=0;i<=ny;i++){
        int run=0;
        for(int j=0;j<nx;j++){
            bool above = (i>0) && cov[i-1][j];
            bool below = (i<ny) && cov[i][j];
            bool b = above!=below;
            if(b) run++;
            else { if(run){ sides++; run=0; } }
        }
        if(run) sides++;
    }
    // 纵向边界
    for(int j=0;j<=nx;j++){
        int run=0;
        for(int i=0;i<ny;i++){
            bool left = (j>0) && cov[i][j-1];
            bool right = (j<nx) && cov[i][j];
            bool b = left!=right;
            if(b) run++;
            else { if(run){ sides++; run=0; } }
        }
        if(run) sides++;
    }
    return sides;
}
int main(){
    int T; scanf("%d",&T);
    while(T--){
        int a[3],b[3];
        for(int i=0;i<3;i++) scanf("%d %d",&a[i],&b[i]);
        int best=8;
        int perm[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
        for(int p=0;p<6;p++){
            int r0=perm[p][0], r1=perm[p][1], r2=perm[p][2];  // r2 是单独那个
            for(int mask=0;mask<8;mask++){
                int w[3],h[3];
                int rr[3]={r0,r1,r2};
                for(int t=0;t<3;t++){
                    int base=(mask>>t)&1;
                    if(base){ w[t]=b[rr[t]]; h[t]=a[rr[t]]; }
                    else { w[t]=a[rr[t]]; h[t]=b[rr[t]]; }
                }
                // 先拼 0、1 这一块，再把 2 补上去
                for(int pairMode=0;pairMode<2;pairMode++)
                for(int place=0;place<2;place++)
                for(int inner=0;inner<2;inner++)for(int outer=0;outer<2;outer++){
                    int x[3],y[3];
                    int Wp,Hp;
                    if(pairMode==0){          // 0 在下、1 在上
                        Wp=max(w[0],w[1]); Hp=h[0]+h[1];
                        x[0]=inner? Wp-w[0]:0; y[0]=0;
                        x[1]=inner? Wp-w[1]:0; y[1]=h[0];
                    } else {                   // 0 在左、1 在右
                        Wp=w[0]+w[1]; Hp=max(h[0],h[1]);
                        x[0]=0; y[0]=inner? Hp-h[0]:0;
                        x[1]=w[0]; y[1]=inner? Hp-h[1]:0;
                    }
                    if(place==0){              // 2 放在整块上方
                        x[2]=outer? max(Wp,w[2])-w[2]:0;
                        y[2]=Hp;
                    } else {                   // 2 放在整块右侧
                        x[2]=Wp;
                        y[2]=outer? max(Hp,h[2])-h[2]:0;
                    }
                    best=min(best, sideCnt(x,y,w,h));
                }
            }
        }
        printf("%d\n", best);
    }
    return 0;
}
