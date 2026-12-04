#include <bits/stdc++.h>
using namespace std;
struct Win { int top, left, h, w; };
int main(){
    int N, M, K;
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;
    unordered_map<int, Win> win;
    vector<int> order;            // 从底到顶
    char canvas[260][260];
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) canvas[i][j] = '.';
    auto bringTop = [&](int pid){
        order.erase(remove(order.begin(), order.end(), pid), order.end());
        order.push_back(pid);
    };
    for (int k = 0; k < K; k++) {
        char op[16]; scanf("%s", op);
        string s(op);
        if (s == "new") {
            int pid, top, left, h, w;
            scanf("%d %d %d %d %d", &pid, &top, &left, &h, &w);
            win[pid] = {top, left, h, w};
            bringTop(pid);
        } else if (s == "move") {
            int pid, dv, dhw; scanf("%d %d %d", &pid, &dv, &dhw);
            win[pid].top += dv; win[pid].left += dhw;
            bringTop(pid);
        } else if (s == "resize") {
            int pid, h, w; scanf("%d %d %d", &pid, &h, &w);
            win[pid].h = h; win[pid].w = w;
            bringTop(pid);
        } else if (s == "close") {
            int pid; scanf("%d", &pid);
            win.erase(pid);
            order.erase(remove(order.begin(), order.end(), pid), order.end());
        } else if (s == "active") {
            int pid; scanf("%d", &pid);
            bringTop(pid);
        }
    }
    for (int pid : order) {                     // 从底往顶覆盖绘制
        Win &x = win[pid];
        int r0 = x.top, c0 = x.left, r1 = x.top + x.h - 1, c1 = x.left + x.w - 1;
        for (int i = max(0, r0); i <= min(N - 1, r1); i++)
            for (int j = max(0, c0); j <= min(M - 1, c1); j++) {
                bool corner = (i == r0 || i == r1) && (j == c0 || j == c1);
                bool hEdge  = (i == r0 || i == r1);
                bool vEdge  = (j == c0 || j == c1);
                if (corner) canvas[i][j] = '+';
                else if (hEdge) canvas[i][j] = '-';
                else if (vEdge) canvas[i][j] = '|';
                else canvas[i][j] = ' ';
            }
    }
    for (int i = 0; i < N; i++) { for (int j = 0; j < M; j++) putchar(canvas[i][j]); putchar('\n'); }
    return 0;
}
