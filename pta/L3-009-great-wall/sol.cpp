#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Pt { ll x, y; };

static __int128 cross(const Pt& a, const Pt& b, const Pt& c) {
    return (__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Pt> p(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &p[i].x, &p[i].y);

    vector<int> st;
    st.reserve(n);
    for (int i = 0; i < n; ++i) {
        while (st.size() >= 2 &&
               cross(p[st[st.size() - 2]], p[st[st.size() - 1]], p[i]) <= 0)
            st.pop_back();
        st.push_back(i);
    }
    printf("%d\n", (int)st.size() - 1);
    return 0;
}
