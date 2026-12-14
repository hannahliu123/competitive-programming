// USACO 2026 Second Contest, Silver
// Problem 2. Declining Invitations

// Got idea and started implementation after 40 mins. Then the stupid implementation
// itself took my like 50 minutes agrhhh the main issue was really indexing ig but
// oh well this was great practice. holy moly bro how tf did implementation take that
// long?? like that did NOT feel like almost an hour wth

// oh also i cannot be making copies of vectors liek that without passing by reference

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, C; cin >> N >> C;
    vector<int> f(C);
    for (auto& i : f) cin >> i;
    vector<int> p(N);
    for (auto& i : p) { cin >> i; i--; }
    
    vector<int> selection(N, C+1);  // each contestant's current selection, 0-indexed
    vector<pair<vector<int>,int>> owners(C);  // 0-indexed
    
    for (int i=0; i < N; i++) {
        int n; cin >> n;
        for (int j=0; j < n; j++) {
            int c; cin >> c; c--;
            owners[c].first.push_back(i);
        }
    }

    long long ans = 0;
    for (int i=0; i < C; i++) {
        auto& v = owners[i].first;
        int chosen = 0;
        for (auto& j = owners[i].second; j <= v.size(); j++) {
            if (j == v.size() || chosen==f[i]) break;
            int option = v[j];
            if (selection[option] > i) {    // in this case, == C+1
                chosen++;
                selection[option] = i;
                ans += option+1;
            }
        }
    }

    cout << ans << '\n';
    for (int i=0; i < N-1; i++) {
        int c = selection[p[i]];
        selection[p[i]] = -1;   // dead
        int rem = p[i];

        while (true) {
            if (c == C+1) break;
            ans -= rem+1;
            auto& v = owners[c].first;
            bool chosen = false;
            for (auto& j = owners[c].second; j <= v.size(); j++) {
                if (j == v.size() && !chosen) { c=C+1; break; }
                if (chosen) break;
                int option = v[j];
                if (selection[option] > c) {
                    int placeholder = c;
                    c = selection[option];
                    rem = option;
                    selection[option] = placeholder;
                    ans += option+1;
                    chosen = true;
                }
            }
        }

        cout << ans << '\n';
    }
}