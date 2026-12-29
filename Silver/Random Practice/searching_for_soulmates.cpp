// USACO 2022 January Contest, Silver
// Problem 1. Searching for Soulmates

// Start: 9:04
// End: 10:06           1 hr 2 mins

// i lowkey overcomplicated this so much at first this was actually a very simple problem.
// i guess looking for a greedy solution kinda helped and i kept my work relatively organized
// so i didn't lose track of stuff. i wasn't like completely confident in this solution but
// it theoretically works sooo yay we take that

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N; cin >> N;
    while (N--) {
        long long a, b; cin >> a >> b;

        vector<long long> v{};
        long long f = b;
        while (f>0) {
            v.push_back(f);
            if (f%2==1) f--;
            else f /= 2;
        } reverse(v.begin(), v.end());

        long long ans = LONG_LONG_MAX;
        for (int i=0; i <= 60; i++) {
            if (a < (1LL<<i)) break;
            long long div=0, add=0;
            long long x = a;
            // first divide by 2 i times
            while (div < i) {
                if (x%2==1) {
                    x += 1;
                    add++;
                } x /= 2;
                div++;
            }
            if (x > b) continue;
            auto it = lower_bound(v.begin(), v.end(), x);
            long long reach = *it;
            add += (reach-x);
            long long dub = v.size() - (it-v.begin()) - 1;
            ans = min(ans, div+add+dub);
        }

        cout << ans << '\n';
    }
}