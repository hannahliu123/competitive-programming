// USACO 2021 US Open, Silver
// Problem 1. Maze Tac Toe

// yea if this were a real contest i would NOT do all this for that silly last tc

#include <bits/stdc++.h>
using namespace std;

int N;
vector<vector<vector<int>>> grid;
bool visited[25][25][19683];   // pos, 3x3 state (9 slots)
set<int> ans;
vector<int> pow3;

bool valid(int i, int j) {
    return i>=0 && i<N && j>=0 && j<N && grid[i][j][0]!=-1;
}

bool good(int s) {
    if (s/pow3[1]%3==2) {
        if (s/pow3[0]%3==1 && s/pow3[2]%3==2) return true;
        if (s/pow3[0]%3==2 && s/pow3[2]%3==1) return true;
    } if (s/pow3[5]%3==2) {
        if (s/pow3[2]%3==1 && s/pow3[8]%3==2) return true;
        if (s/pow3[2]%3==2 && s/pow3[8]%3==1) return true;
    } if (s/pow3[3]%3==2) {
        if (s/pow3[0]%3==1 && s/pow3[6]%3==2) return true;
        if (s/pow3[0]%3==2 && s/pow3[6]%3==1) return true;
    } if (s/pow3[7]%3==2) {
        if (s/pow3[6]%3==1 && s/pow3[8]%3==2) return true;
        if (s/pow3[6]%3==2 && s/pow3[8]%3==1) return true;
    } if (s/pow3[4]%3==2) {
        if (s/pow3[0]%3==1 && s/pow3[8]%3==2) return true;
        if (s/pow3[0]%3==2 && s/pow3[8]%3==1) return true;
        if (s/pow3[1]%3==1 && s/pow3[7]%3==2) return true;
        if (s/pow3[1]%3==2 && s/pow3[7]%3==1) return true;
        if (s/pow3[2]%3==1 && s/pow3[6]%3==2) return true;
        if (s/pow3[2]%3==2 && s/pow3[6]%3==1) return true;
        if (s/pow3[5]%3==1 && s/pow3[3]%3==2) return true;
        if (s/pow3[5]%3==2 && s/pow3[3]%3==1) return true;
    }
    return false;
}

void dfs(pair<int,int> pos, int state) {
    int x=pos.first, y=pos.second;
    int a = grid[x][y][0];
    if (a > 0) {
        int i=grid[x][y][1], j=grid[x][y][2];
        int idx = 3*i+j;
        if ((state/pow3[idx])%3==0) {
            state = state + a*pow3[idx];
        }
    }

    if (visited[x][y][state]) return;
    visited[x][y][state] = true;
    if (good(state)) {
        ans.insert(state);
        return;
    }

    if (valid(x-1,y)) dfs({x-1,y}, state);
    if (valid(x+1,y)) dfs({x+1,y}, state);
    if (valid(x,y-1)) dfs({x,y-1}, state);
    if (valid(x,y+1)) dfs({x,y+1}, state);
}

int main() {
    cin >> N;
    grid.resize(N, vector<vector<int>>(N, vector<int>{0,0,0}));
    pair<int,int> start;
    for (int i=0; i < N; i++) {
        for (int j=0; j < N; j++) {
            char a, b, c; cin >> a >> b >> c;
            if (a=='B') start = make_pair(i,j);
            else if (a=='#') grid[i][j] = {-1,-1,-1};
            else if (a=='M') grid[i][j] = {1,b-'0'-1,c-'0'-1};
            else if (a=='O') grid[i][j] = {2,b-'0'-1,c-'0'-1};
        }
    }

    pow3.clear(); pow3.resize(10);
    pow3[0] = 1;
    for (int i=1; i<=9; i++) pow3[i] = pow3[i-1]*3;

    ans.clear();
    dfs(start, 0);

    cout << ans.size() << '\n';
}