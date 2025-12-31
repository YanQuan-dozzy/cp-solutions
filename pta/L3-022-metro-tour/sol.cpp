#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 205;
static const int INF = 1000000000;

int dist_[MAXN][MAXN];
bool isEnd[MAXN];
bitset<MAXN> reach_[MAXN];

static inline int nextInt(const string &s, int &p) {
    int n = (int)s.size();
    while (p < n && (s[p] < '0' || s[p] > '9')) ++p;
    int x = 0;
    while (p < n && s[p] >= '0' && s[p] <= '9') {
        x = x * 10 + (s[p] - '0');
        ++p;
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) dist_[i][j] = INF;
        dist_[i][i] = 0;
    }

    string line;
    getline(cin, line); // 消耗第一行行尾

    for (int i = 0; i < M; ++i) {
        do {
            getline(cin, line);
        } while (line.find_first_not_of(" \t\r\n") == string::npos);

        int p = 0;
        int first = nextInt(line, p) - 1;
        int prev = first;
        int last = first;

        while (true) {
            while (p < (int)line.size() && (line[p] < '0' || line[p] > '9')) ++p;
            if (p >= (int)line.size()) break;

            int w = nextInt(line, p);
            int cur = nextInt(line, p) - 1;

            if (w < dist_[prev][cur]) {
                dist_[prev][cur] = w;
                dist_[cur][prev] = w;
            }

            prev = cur;
            last = cur;
        }

        isEnd[first] = true;
        isEnd[last] = true;
    }

    // Floyd，int 足够：最短路最多 N-1 条边，每条边 <= 1e6
    for (int k = 0; k < N; ++k) {
        int *dk = dist_[k];
        for (int i = 0; i < N; ++i) {
            int dik = dist_[i][k];
            if (dik == INF) continue;

            int *di = dist_[i];
            for (int j = 0; j < N; ++j) {
                int nd = dik + dk[j];
                if (nd < di[j]) di[j] = nd;
            }
        }
    }

    // 预处理每个站点的所有下一步可能站点，并做传递闭包
    for (int u = 0; u < N; ++u) {
        vector<int> ord;
        ord.reserve(N);

        for (int v = 0; v < N; ++v) {
            if (dist_[u][v] != INF) ord.push_back(v);
        }

        sort(ord.begin(), ord.end(), [&](int a, int b) {
            return dist_[u][a] < dist_[u][b];
        });

        reach_[u].set(u); // 起点本身也能拍照

        for (int l = 0; l < (int)ord.size(); ) {
            int r = l;
            int fare = 2 + dist_[u][ord[l]] / K;

            while (r < (int)ord.size() &&
                   2 + dist_[u][ord[r]] / K == fare) {
                ++r;
            }

            // ord 已按距离升序，组内最后一个就是最大距离
            int mx = dist_[u][ord[r - 1]];

            for (int t = l; t < r; ++t) {
                int v = ord[t];
                if (dist_[u][v] == mx || isEnd[v]) {
                    reach_[u].set(v);
                }
            }

            l = r;
        }
    }

    // bitset 传递闭包
    for (int k = 0; k < N; ++k) {
        for (int i = 0; i < N; ++i) {
            if (reach_[i].test(k)) {
                reach_[i] |= reach_[k];
            }
        }
    }

    int Q;
    cin >> Q;

    string out;
    out.reserve((size_t)Q * N * 4);

    while (Q--) {
        int s;
        cin >> s;
        --s;

        bool first = true;
        for (int v = 0; v < N; ++v) {
            if (!reach_[s].test(v)) continue;

            if (!first) out.push_back(' ');
            out += to_string(v + 1);
            first = false;
        }
        out.push_back('\n');
    }

    cout << out;
    return 0;
}
