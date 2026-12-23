// USACO 2024 December Contest, Silver
// Problem 3. 2D Conveyor Belt

// ohhh the key for this problem was not only evaluating edges from last to first, but
// also reversing the edges themselves, not just the order in which they're processed!
// omg how did i not think of thats

// Implementation: 1:06 - 1:39      33 mins

#include <bits/stdc++.h>
using namespace std;

int N;
vector<vector<vector<int>>> grid;  // type (?=0, L=1, R=2, U=3, D=4), good?
int usable;

void floodfill(int r, int c) {
    if (grid[r][c][1]) return;  // already visited (good)

    grid[r][c][1] = 1;
    usable++;
    if (r>0 && (grid[r-1][c][0]==0 || grid[r-1][c][0]==4)) floodfill(r-1, c);
    if (r<N-1 && (grid[r+1][c][0]==0 || grid[r+1][c][0]==3)) floodfill(r+1, c);
    if (c>0 && (grid[r][c-1][0]==0 || grid[r][c-1][0]==2)) floodfill(r, c-1);
    if (c<N-1 && (grid[r][c+1][0]==0 || grid[r][c+1][0]==1)) floodfill(r, c+1);
}

int main() {
    int Q; cin >> N >> Q;
    grid.clear(); grid.resize(N, vector<vector<int>>(N, vector<int>{0, 0}));
    vector<pair<int,int>> upd(Q);
    map<char,int> m{{'L',1},{'R',2},{'U',3},{'D',4}};
    for (int i=0; i < Q; i++) {
        int r, c; char t; cin >> r >> c >> t; r--; c--;
        upd[i] = {r,c};
        grid[r][c][0] = m[t];
    }

    usable = 0;
    for (int j=0; j < N; j++) {
        if (grid[0][j][1]==0 && (grid[0][j][0]==0 || grid[0][j][0]==3)) floodfill(0,j);
    }
    for (int j=0; j < N; j++) {
        if (grid[N-1][j][1]==0 && (grid[N-1][j][0]==0 || grid[N-1][j][0]==4)) floodfill(N-1,j);
    }
    for (int i=0; i < N; i++) {
        if (grid[i][0][1]==0 && (grid[i][0][0]==0 || grid[i][0][0]==1)) floodfill(i,0);
    }
    for (int i=0; i < N; i++) {
        if (grid[i][N-1][1]==0 && (grid[i][N-1][0]==0 || grid[i][N-1][0]==2)) floodfill(i,N-1);
    }

    vector<int> ans(Q);
    for (int i=Q-1; i >= 0; i--) {
        ans[i] = N*N - usable;

        int r=upd[i].first, c=upd[i].second;
        grid[r][c][0] = 0;  // becomes ?
        if (grid[r][c][1] == 1) continue;   // it was already good
        
        bool good = false;  // will it become good?
        if (r==0 || grid[r-1][c][1]) good = true;
        if (r==N-1 || grid[r+1][c][1]) good = true;
        if (c==0 || grid[r][c-1][1]) good = true;
        if (c==N-1 || grid[r][c+1][1]) good = true;
        
        if (!good) continue;    // stays bad

        // now check if it causes others to become usable
        floodfill(r,c);
    }

    for (auto& i : ans) cout << i << '\n';
}