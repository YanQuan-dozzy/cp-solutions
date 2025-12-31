#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> photos(M);
    vector<char> female(N, 0);

    auto parsePerson = [&](const string& s) -> int {
        bool isFemale = (!s.empty() && s[0] == '-');
        int id = abs(stoi(s));
        female[id] = isFemale;
        return id;
    };

    for (int i = 0; i < M; ++i) {
        int K;
        cin >> K;

        photos[i].resize(K);
        for (int j = 0; j < K; ++j) {
            string s;
            cin >> s;
            photos[i][j] = parsePerson(s);
        }
    }

    string sa, sb;
    cin >> sa >> sb;

    int A = parsePerson(sa);
    int B = parsePerson(sb);

    vector<double> scoreA(N, 0.0), scoreB(N, 0.0);

    for (const auto& photo : photos) {
        int K = (int)photo.size();
        double add = 1.0 / K;

        bool hasA = false, hasB = false;

        for (int p : photo) {
            if (p == A) hasA = true;
            if (p == B) hasB = true;
        }

        if (hasA) {
            for (int p : photo) {
                if (female[p] != female[A]) {
                    scoreA[p] += add;
                }
            }
        }

        if (hasB) {
            for (int p : photo) {
                if (female[p] != female[B]) {
                    scoreB[p] += add;
                }
            }
        }
    }

    const double EPS = 1e-9;

    double maxA = -1.0, maxB = -1.0;

    for (int i = 0; i < N; ++i) {
        if (female[i] != female[A])
            maxA = max(maxA, scoreA[i]);
        if (female[i] != female[B])
            maxB = max(maxB, scoreB[i]);
    }

    vector<int> bestA, bestB;

    for (int i = 0; i < N; ++i) {
        if (female[i] != female[A] && fabs(scoreA[i] - maxA) <= EPS)
            bestA.push_back(i);
    }

    for (int i = 0; i < N; ++i) {
        if (female[i] != female[B] && fabs(scoreB[i] - maxB) <= EPS)
            bestB.push_back(i);
    }

    auto signedId = [&](int id) -> string {
        return (female[id] ? "-" : "") + to_string(id);
    };

    bool mutualTop =
        fabs(scoreA[B] - maxA) <= EPS &&
        fabs(scoreB[A] - maxB) <= EPS;

    if (mutualTop) {
        cout << signedId(A) << ' ' << signedId(B) << '\n';
    } else {
        for (int v : bestA) {
            cout << signedId(A) << ' ' << signedId(v) << '\n';
        }

        for (int v : bestB) {
            cout << signedId(B) << ' ' << signedId(v) << '\n';
        }
    }

    return 0;
}
