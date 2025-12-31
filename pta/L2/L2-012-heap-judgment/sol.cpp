#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> heap(1);
    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        heap.push_back(x);
        int idx = (int)heap.size() - 1;
        while (idx > 1 && heap[idx] < heap[idx / 2]) {
            swap(heap[idx], heap[idx / 2]);
            idx /= 2;
        }
    }

    unordered_map<int, int> pos;
    for (int i = 1; i <= N; ++i) pos[heap[i]] = i;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (M--) {
        string line;
        getline(cin, line);

        stringstream ss(line);
        vector<int> nums;
        string relation, token;

        while (ss >> token) {
            bool isNumber = false;
            if (!token.empty()) {
                if (isdigit((unsigned char)token[0])) isNumber = true;
                else if (token[0] == '-' && token.size() > 1 &&
                         isdigit((unsigned char)token[1])) isNumber = true;
            }

            if (isNumber) nums.push_back(stoi(token));
            else relation += token + " ";
        }

        int x = nums[0];
        bool ok = false;

        if (relation.find("root") != string::npos) {
            ok = (pos[x] == 1);
        } else if (relation.find("siblings") != string::npos) {
            int y = nums[1];
            int px = pos[x], py = pos[y];
            ok = (px != 1 && py != 1 && px / 2 == py / 2);
        } else if (relation.find("parent") != string::npos) {
            int y = nums[1];
            ok = (pos[x] == pos[y] / 2);
        } else if (relation.find("child") != string::npos) {
            int y = nums[1];
            ok = (pos[x] / 2 == pos[y]);
        }

        cout << (ok ? 'T' : 'F') << '\n';
    }

    return 0;
}
