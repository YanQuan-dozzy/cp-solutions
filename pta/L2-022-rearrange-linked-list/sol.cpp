#include <bits/stdc++.h>
using namespace std;

int main() {
    int head, N;
    scanf("%d %d", &head, &N);

    const int MAX_ADDR = 100000;
    vector<int> data(MAX_ADDR, 0), nxt(MAX_ADDR, -1);

    for (int i = 0; i < N; ++i) {
        int addr, val, nextAddr;
        scanf("%d %d %d", &addr, &val, &nextAddr);
        data[addr] = val;
        nxt[addr] = nextAddr;
    }

    vector<int> order;
    int cur = head;
    while (cur != -1) {
        order.push_back(cur);
        cur = nxt[cur];
    }

    int M = (int)order.size();
    vector<int> reordered;
    reordered.reserve(M);

    for (int i = 0; i < M; ++i) {
        if (i % 2 == 0) reordered.push_back(order[M - 1 - i / 2]);
        else reordered.push_back(order[i / 2]);
    }

    for (int i = 0; i < M; ++i) {
        int addr = reordered[i];
        int nextAddr = (i + 1 < M ? reordered[i + 1] : -1);

        if (nextAddr == -1) printf("%05d %d -1\n", addr, data[addr]);
        else printf("%05d %d %05d\n", addr, data[addr], nextAddr);
    }

    return 0;
}
