// 蓝桥杯 2026 国赛 C/C++ A 组 · G · 核心任务调度
// 题意：单位时长任务，带截止时间 t、价值 w、是否核心；先最大化完成的核心任务数，再最大化总价值。
// 做法：调度可行集构成拟阵。给核心任务赋权 INF+w、普通任务赋权 w（INF 大于所有价值之和），
// 按截止时间升序扫描，贪心加入；一旦已选数量超过当前截止时间，弹出复合权值最小的任务。
// 弹出优先级：先弹普通任务（价值小者优先），普通弹完才弹核心（价值小者优先），正好契合两级目标。
// 复杂度：O(N log N)。
#include <bits/stdc++.h>
using namespace std;

struct Job {
    long long key;
    long long w;
    int core;
};

struct Cmp {
    bool operator()(const Job &a, const Job &b) const {
        return a.key > b.key; // 小根堆
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    struct T { long long t, w; int core; };
    vector<T> jobs(N);
    long long sumW = 0;
    for (int i = 0; i < N; ++i) {
        cin >> jobs[i].t >> jobs[i].w >> jobs[i].core;
        sumW += jobs[i].w;
    }
    sort(jobs.begin(), jobs.end(), [](const T &a, const T &b) {
        return a.t < b.t;
    });

    const long long INF = sumW + 1;
    priority_queue<Job, vector<Job>, Cmp> pq;
    long long total = 0;
    int coreCnt = 0;

    for (const auto &j : jobs) {
        long long key = (j.core ? INF + j.w : j.w);
        pq.push({key, j.w, j.core});
        total += j.w;
        coreCnt += j.core;
        while ((long long)pq.size() > j.t) {
            Job worst = pq.top();
            pq.pop();
            total -= worst.w;
            coreCnt -= worst.core;
        }
    }

    cout << coreCnt << ' ' << total << '\n';
    return 0;
}
