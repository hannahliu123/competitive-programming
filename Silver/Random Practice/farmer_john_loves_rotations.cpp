// USACO 2026 Second Contest, Silver
// Problem 3. Farmer John Loves Rotations

// Start 7:27
// End: 7:28        1 hour 1 min

// Okay i think i have a solution idea after 30 mins but im not entirely sure if it
// actually works. Okay i confirmed that it did in fact work but i feel like my
// implementation was wayyy too slow

// my solution involved separating paths from forward only, backward only, then forw
// then bwd or bwd then fwd by reusing solutions from fwd only and bwd only. 

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N; cin >> N;
    vector<int> a(N);
    set<int> uniquea;
    for (auto& i : a) {
        cin >> i;
        uniquea.insert(i);
    }
    int n = uniquea.size();

    vector<int> f(N);
    map<int,int> seen{};
    int uniqueseen = 0;
    int j=-1;
    pair<int,int> minf{N,-1};
    for (int i=0; i < N; i++) {
        while (uniqueseen < n) {
            j = (j+1)%N;
            seen[a[j]]++;
            if (seen[a[j]]==1) uniqueseen++;
        }
        if (j>i) f[i] = j-i;
        else f[i] = j+N-i;

        if (f[i] <= minf.first) {
            minf = {f[i], i};
        }

        seen[a[i]]--;
        if (seen[a[i]]==0) uniqueseen--;
    }
    vector<int> b(N);
    uniqueseen = 0; j=N;
    seen.clear();
    pair<int,int> minb{N,-1};
    for (int i=N-1; i >= 0; i--) {
        while (uniqueseen < n) {
            j = (j-1+N)%N;
            seen[a[j]]++;
            if (seen[a[j]]==1) uniqueseen++;
        }
        if (i>j) b[i] = i-j;
        else b[i] = i+N-j;

        if (b[i] <= minb.first) {
            minb = {b[i], i};
        }

        seen[a[i]]--;
        if (seen[a[i]]==0) uniqueseen--;
    }

    int pre = minf.first;
    for (int i=(minf.second+1)%N; i != minf.second; i=(i+1)%N) {
        f[i] = min(f[i], pre+1);
        pre = f[i];
    }
    pre = minb.first;
    for (int i=(minb.second-1)%N; i != minb.second; i=(i+N-1)%N) {
        b[i] = min(b[i], pre+1);
        pre = b[i];
    }

    for (int i=0; i < N; i++) {
        cout << min(f[i],b[i]);
        if (i!=N-1) cout << ' ';
    } cout << '\n';
}