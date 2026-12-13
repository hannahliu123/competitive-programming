// USACO 2026 Second Contest, Silver
// Problem 1. Cow-libi 2

// the only thing to notice is that if you compare pairs of two adjacent cows in
// the correct original order, if they were the same, they'd both call eachother J
// and if they were different, they'd both call eachother N. It's impossible for one
// to call the other N and the other to call one J. So, as long as we reorder the
// L/R pairs such that R_i and L_i+1 are the same, we can use that to form a solution.

// notice now that the number of NJ and JN must be equal in order for a solution to
// exist. also there can't be a JJ and NN but no NJ/JN. also, after constructing a
// greedy order of {NN}...NJ{JJ}...JN{NJJN}..., the wrap around at the end requires
// there to have been an even number of Ns. Why? well every time there's an N, that
// means the farmer of the cow switches. In order for everythign to line up at the
// end, there has to be an even number of switches.

// oml stupid freaking output format tspmo

#include <bits/stdc++.h>
using namespace std;

int main() {
    // freopen("cow-libi2.out", "w", stdout);
    int t, C; cin >> t >> C;
    while (t--) {
        int N; cin >> N;
        vector<char> l(N);
        for (auto& i : l) cin >> i;
        vector<int> jj, nn, jn, nj;
        for (int i=0; i < N; i++) {
            char r; cin >> r;
            if (l[i]=='N' && r=='N') nn.push_back(i+1);
            if (l[i]=='N' && r=='J') nj.push_back(i+1);
            if (l[i]=='J' && r=='J') jj.push_back(i+1);
            if (l[i]=='J' && r=='N') jn.push_back(i+1);
        }

        if (jn.size()!=nj.size() || (nn.size()>0 && jj.size()>0 && jn.size()==0) || (nn.size()+nj.size())%2==1) {
            cout << "NO\n"; continue;
        }

        cout << "YES\n";
        if (C==0) continue;

        int curr = 0;   // 0 = J, 1 = N
        vector<int> ans{};
        for (int i=0; i < nn.size(); i++) {
            cout << nn[i];
            if (nj.size()>0 || i != nn.size()-1) cout << ' ';
            ans.push_back(curr);
            curr = (curr+1)%2;
        } 
        if (nj.size()>0) {
            cout << nj[nj.size()-1] << ' ';
            nj.pop_back();
            ans.push_back(curr);
        }
        for (int i=0; i < jj.size(); i++) {
            cout << jj[i];
            if (jn.size()>0 || i != jj.size()-1) cout << ' ';
            ans.push_back(curr);
        } 
        if (jn.size()>0) {
            cout << jn[jn.size()-1];
            if (jn.size()>1) cout << ' ';
            jn.pop_back();
            ans.push_back(curr);
            curr = (curr+1)%2;
        }
        for (int i=0; i < nj.size(); i++) {
            cout << nj[i] << ' ' << jn[i];
            if (i != nj.size()-1) cout << ' ';
            ans.push_back(curr);
            ans.push_back(curr);
            curr = (curr+1)%2;
        }
        
        cout << '\n';
        for (auto& i : ans) {
            if (i==0) cout << "J";
            else cout << "N";
        } cout << '\n';
    }
}