// USACO 2021 US Open, Silver
// Problem 2. Do You Know Your ABCs?

// I feel like i have the solution, which is just to brute force through all possible
// orderings/positions of the N given items within 7 slots then just count how many are
// valid. but i have absolutely no idea how to go about implementing this

// ahhh this is one of those problems where you can try all possibilities under some
// simplification (in this cass the positive difference between two numbers) to see
// if that creates a valid solution!!!

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int N; cin >> N;
        vector<int> x(N);
        for (auto& i : x) cin >> i;
        sort(x.rbegin(), x.rend());
        vector<int> original = x;

        set<vector<int>> ans{};
        for (int i=0; i < N; i++) {
            for (int j=i+1; j < N; j++) {
                x.push_back(x[i]-x[j]);
            }
        } sort(x.begin(), x.end());
        x.erase(unique(x.begin(), x.end()), x.end());

        for (int a=0; a < x.size(); a++) {
            int A = x[a];
            for (int b=a; b < x.size(); b++) {
                int B = x[b];
                for (int c=b; c < x.size(); c++) {
                    int C = x[c];
                    bool pos = true;
                    for (auto& i : original) {
                        if (i!=A && i!=B && i!=C && i!=A+B && i!=A+C && i!=C+B && i!=A+B+C) {
                            pos = false; break;
                        }
                    }
                    if (pos) {
                        ans.insert({A,B,C});
                    }
                }
            }
        }
        
        cout << ans.size() << '\n';
    }
}