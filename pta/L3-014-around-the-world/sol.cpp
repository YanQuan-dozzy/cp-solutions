#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int edges;
    int transfers;
};

struct Node {
    int company;
    int station;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    unordered_map<string, int> stationId;
    vector<string> stationName;

    auto getId = [&](const string& s) -> int {
        auto it = stationId.find(s);
        if (it != stationId.end()) return it->second;
        int id = (int)stationName.size();
        stationId[s] = id;
        stationName.push_back(s);
        return id;
    };

    vector<Node> nodes;
    vector<vector<int>> lineOccurrences(N);

    for (int i = 0; i < N; ++i) {
        int M;
        cin >> M;

        lineOccurrences[i].resize(M);
        for (int j = 0; j < M; ++j) {
            string s;
            cin >> s;
            int st = getId(s);
            lineOccurrences[i][j] = (int)nodes.size();
            nodes.push_back({i, st});
        }
    }

    int V = (int)nodes.size();
    vector<vector<Edge>> graph(V);

    auto addEdge = [&](int u, int v, int e, int t) {
        graph[u].push_back({v, e, t});
        graph[v].push_back({u, e, t});
    };

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j + 1 < (int)lineOccurrences[i].size(); ++j) {
            int u = lineOccurrences[i][j];
            int v = lineOccurrences[i][j + 1];
            addEdge(u, v, 1, 0);
        }
    }

    vector<vector<int>> atStation(stationName.size());
    for (int i = 0; i < V; ++i) {
        atStation[nodes[i].station].push_back(i);
    }

    for (const auto& group : atStation) {
        for (int i = 0; i < (int)group.size(); ++i) {
            for (int j = i + 1; j < (int)group.size(); ++j) {
                int u = group[i], v = group[j];
                int t = (nodes[u].company == nodes[v].company) ? 0 : 1;
                addEdge(u, v, 0, t);
            }
        }
    }

    int K;
    cin >> K;

    while (K--) {
        string sa, sb;
        cin >> sa >> sb;

        auto itStart = stationId.find(sa);
        auto itEnd = stationId.find(sb);

        if (itStart == stationId.end() || itEnd == stationId.end()) {
            cout << "Sorry, no line is available.\n";
            continue;
        }

        int startStation = itStart->second;
        int endStation = itEnd->second;

        if (startStation == endStation) {
            cout << "0\n";
            continue;
        }

        const int INF = 1e9;
        vector<int> distE(V, INF), distT(V, INF), parent(V, -1);

        priority_queue<tuple<int, int, int>,
                       vector<tuple<int, int, int>>,
                       greater<tuple<int, int, int>>> pq;

        for (int u : atStation[startStation]) {
            distE[u] = 0;
            distT[u] = 0;
            pq.push({0, 0, u});
        }

        while (!pq.empty()) {
            auto [de, dt, u] = pq.top();
            pq.pop();

            if (de != distE[u] || dt != distT[u]) continue;

            for (const auto& e : graph[u]) {
                int ne = de + e.edges;
                int nt = dt + e.transfers;

                if (ne < distE[e.to] ||
                    (ne == distE[e.to] && nt < distT[e.to])) {
                    distE[e.to] = ne;
                    distT[e.to] = nt;
                    parent[e.to] = u;
                    pq.push({ne, nt, e.to});
                }
            }
        }

        int best = -1;
        for (int u : atStation[endStation]) {
            if (best == -1 ||
                distE[u] < distE[best] ||
                (distE[u] == distE[best] && distT[u] < distT[best])) {
                best = u;
            }
        }

        if (best == -1 || distE[best] == INF) {
            cout << "Sorry, no line is available.\n";
            continue;
        }

        vector<int> path;
        for (int u = best; u != -1; u = parent[u]) {
            path.push_back(u);
        }
        reverse(path.begin(), path.end());

        struct Leg {
            int company;
            int from;
            int to;
        };
        vector<Leg> legs;

        int i = 0;
        int P = (int)path.size();

        while (i + 1 < P) {
            int u = path[i], v = path[i + 1];

            if (nodes[u].station == nodes[v].station) {
                ++i;
                continue;
            }

            int company = nodes[u].company;
            int from = nodes[u].station;

            int j = i;
            while (j + 1 < P &&
                   nodes[path[j]].station != nodes[path[j + 1]].station &&
                   nodes[path[j]].company == company) {
                ++j;
            }

            int to = nodes[path[j]].station;
            legs.push_back({company, from, to});
            i = j;
        }

        vector<Leg> merged;
        for (const auto& leg : legs) {
            if (!merged.empty() &&
                merged.back().company == leg.company &&
                merged.back().to == leg.from) {
                merged.back().to = leg.to;
            } else {
                merged.push_back(leg);
            }
        }

        cout << distE[best] << '\n';
        for (const auto& leg : merged) {
            cout << "Go by the line of company #" << leg.company + 1
                 << " from " << stationName[leg.from]
                 << " to " << stationName[leg.to] << ".\n";
        }
    }

    return 0;
}
