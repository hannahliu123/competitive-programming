// USACO 2021 US Open, Silver
// Problem 3. Acowdemia

// Start: 8:54
// End: 9:05        yayaya this was so simple (11 mins)

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K, L; cin >> N >> K >> L;
    vector<int> c(N);
    for (auto& i : c) cin >> i;
    sort(c.rbegin(), c.rend());

    int lo=0, hi=N;
    while (lo != hi) {
        int h = (lo+hi+1)/2;
        long long citations = (long long)K*L;
        int cnt = 0;
        for (int i=0; i < N; i++) {
            if (cnt >= h) break;
            if (c[i] >= h) {
                cnt++; continue;
            }
            int add = h - c[i];
            if (add > K || add > citations) break;
            cnt++;
            citations -= add;
        }

        if (cnt >= h) lo = h;
        else hi = h-1;
    }

    cout << lo << '\n';
}