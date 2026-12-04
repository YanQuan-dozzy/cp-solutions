#include <iostream>

using namespace std;
const int MOD = 998244353;
int n, m, f[2][10][10][10][10], ans, u, v;

int main() {
    cin >> n >> m;
    for(int i=1; i<10; i+=2)
    for(int j=0; j<10; j+=2)
    for(int k=1; k<10; k+=2)
    for(int l=0; l<10; l+=2)
    if (i+j+k+l <= m)
        f[1][i][j][k][l] = 1;

    for(int p=5; p<=n; p++) {
        u = p & 1, v = 1 - u;
        for(int i=u; i<10; i+=2)
        for(int j=v; j<10; j+=2)
        for(int k=u; k<10; k+=2)
        for(int l=v; l<10; l+=2) {
            for(int x=u; x<10; x+=2)
                if (i+j+k+l+x <= m)
                    f[v][j][k][l][x] += f[u][i][j][k][l],
                    f[v][j][k][l][x] %= MOD;
            f[u][i][j][k][l] = 0;
        }
    }

    for(int i=(n-3)&1; i<10; i+=2)
    for(int j=(n-2)&1; j<10; j+=2)
    for(int k=(n-1)&1; k<10; k+=2)
    for(int l=n&1; l<10; l+=2) {
        ans += f[v][i][j][k][l];
        ans %= MOD;
    }
    cout << ans << endl;
    return 0;
}
