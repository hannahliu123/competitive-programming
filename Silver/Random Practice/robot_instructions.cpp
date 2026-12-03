// USACO 2022 February Contest, Silver
// Problem 2. Robot Instructions

// i had to look at the solution for a hint

// we can't simulate/reconstruct ALL possible solutions (2^n) but N is still
// very small (<=40), only x2 20 (which if n=20, we would be able to simulate).
// There's really not much we can do in this senario, so using the semi-small
// size of N, it's reasonable to try splitting the N instructions into two
// halves then combining those halves. This technique is sometimes known as
// meet-in-the-middle

// alternatively, for a more efficient solution (editorial), we could use a 
// two pointers approach. so instead of separating the possible points reached
// by how many intstructions it consisits of, we can just keep them together
// and sort by the value of the points reached (one from least to greatest and
// the other reversed). Then, for each position pair in the first half starting
// from the minimum, we find the number of matching points from the second half
// starting from the maximum

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N; cin >> N;
    int xf, yf; cin >> xf >> yf;
    vector<pair<int,int>> v(N);
    for (int i=0; i < N; i++) {
        cin >> v[i].first >> v[i].second;
    }

    vector<vector<pair<int,int>>> v1(N/2 + 1);   // first half (N/2 items)
    vector<vector<pair<int,int>>> v2((N+1)/2 + 1);   // second half ((N+1)/2 items)
    for (int mask=0; mask < (1<<(N/2)); mask++) {
        int on = 0;
        pair<int,int> p = {0,0};
        for (int i=0; i < N/2; i++) {
            if (mask & (1<<i)) {    // use v[i]
                on++;
                p.first += v[i].first;
                p.second += v[i].second;
            }
        }
        v1[on].push_back(p);
    }
    for (int mask=0; mask < (1<<((N+1)/2)); mask++) {
        int on = 0;
        pair<int,int> p = {0,0};
        for (int i=0; i < (N+1)/2; i++) {
            if (mask & (1<<i)) {    // use v[i + N/2]
                on++;
                p.first += v[i + N/2].first;
                p.second += v[i + N/2].second;
            }
        }
        v2[on].push_back(p);
    }

    for (int i=0; i <= (N+1)/2; i++) sort(v2[i].begin(), v2[i].end());

    for (int k=1; k <= N; k++) {
        long long ans = 0;
        for (int c1=min(k,N/2); c1 >= k-min(k,(N+1)/2); c1--) {
            int c2 = k-c1;
            for (auto& p : v1[c1]) {
                pair<int,int> target = {xf-p.first, yf-p.second};
                auto lit = lower_bound(v2[c2].begin(), v2[c2].end(), target);
                auto uit = upper_bound(v2[c2].begin(), v2[c2].end(), target);
                ans += (long long)(uit - lit);
            }
        }
        cout << ans << '\n';
    }
}