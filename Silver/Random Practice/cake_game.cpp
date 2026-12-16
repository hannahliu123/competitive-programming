// USACO 2024 December Contest, Silver
// Problem 1. Cake Game

// Start: 7:36      6 mins to get idea
// End: 7:46        4 mins to implement

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int N; cin >> N;
        vector<int> a(N);
        long long total = 0;
        for (auto& i : a) {
            cin >> i;
            total += i;
        }

        long long b=0, e=0;
        long long curre = 0;
        for (int i=0; i < (N/2)-1; i++) {
            curre += a[i];
        } e = curre;
        int idx = N-1;
        for (int i=(N/2)-2; i >= 0; i--) {
            curre -= a[i];
            curre += a[idx--];
            e = max(e, curre);
        }
        
        cout << (total-e) << ' ' << e << '\n';
    }
}