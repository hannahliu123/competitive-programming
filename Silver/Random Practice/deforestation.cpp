// USACO 2024 December Contest, Silver
// Problem 2. Deforestation

// Start: 7:58
// maybe working solution at 8:32
// stopped: 8:55

// okay i definitely shouldn't have gone so deep into my first solution without making
// more generalization and narrowing the problem down further. also I should've at least
// considered the lower test cases for a few minutes. i should've spent the first 30 mins
// trying way more ideas

// it was pretty easy to figure out that it's optimal to sort intervals by r from l->g
// them plant trees at the ends of intervals as needed. 
// i wanna try implementing this (start 7:48)

#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int N, K; cin >> N >> K;
        vector<int> x(N);
        for (auto& i : x) cin >> i;
        sort(x.begin(), x.end());

        vector<vector<int>> k(K, vector<int>(3));   // sorted by r {r, l, t}
        for (int i=0; i < K; i++) {
            cin >> k[i][1] >> k[i][0] >> k[i][2];
        } sort(k.begin(), k.end());

        set<int> planted{};
        for (int i=0; i < K; i++) {
            int r=k[i][0], l=k[i][1], t=k[i][2];
            auto it =  planted.lower_bound(l);
            int curr = distance(it, planted.end());
            int idx = upper_bound(x.begin(), x.end(), r) - x.begin();
            idx--;
            set<int> add{};
            for (int j=0; j < (t-curr); j++) {
                auto it = lower_bound(planted.begin(), planted.end(), x[idx]);
                while (it!=planted.end() && *it==x[idx]) {
                    idx--;
                    it = lower_bound(planted.begin(), planted.end(), x[idx]);
                }
                planted.insert(x[idx--]);
            }
        }

        cout << x.size()-planted.size() << '\n';
    }
}