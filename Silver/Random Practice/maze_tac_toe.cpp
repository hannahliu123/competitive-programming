// USACO 2021 US Open, Silver
// Problem 1. Maze Tac Toe

// I got stuck after about 40 mins because i knew the bounds were small but i didn't
// know how i could use graph traversal/floodfill to generate ALL possible configurations.
// turns out the answer is just to store position in the state along with the current
// 3x3 tic tac toe grid and so there are stricted criteria to count a state as visited.
// that way, from each box, you can still move in all 4 directions as long as that
// specific state hasn't been visited before. 

// to pass that last test case (tle), you need to optimize the visited set. what you can
// do is store the 3x3 tic tac toe grid as an integer instead of a vector of vectors

#include <bits/stdc++.h>
using namespace std;

int N;
vector<vector<vector<int>>> grid;
set<pair<pair<int,int>, vector<vector<int>>>> visited;   // pos, 3x3 state
set<vector<vector<int>>> ans;

bool valid(int i, int j) {
    return i>=0 && i<N && j>=0 && j<N && grid[i][j][0]!=-1;
}

bool good(vector<vector<int>>& s) {
    if (s[0][1]==2) {
        if (s[0][0]==1 && s[0][2]==2) return true;
        if (s[0][0]==2 && s[0][2]==1) return true;
    } if (s[1][2]==2) {
        if (s[0][2]==1 && s[2][2]==2) return true;
        if (s[0][2]==2 && s[2][2]==1) return true;
    } if (s[1][0]==2) {
        if (s[0][0]==1 && s[2][0]==2) return true;
        if (s[0][0]==2 && s[2][0]==1) return true;
    } if (s[2][1]==2) {
        if (s[2][0]==1 && s[2][2]==2) return true;
        if (s[2][0]==2 && s[2][2]==1) return true;
    } if (s[1][1]==2) {
        if (s[0][0]==1 && s[2][2]==2) return true;
        if (s[0][0]==2 && s[2][2]==1) return true;
        if (s[0][1]==1 && s[2][1]==2) return true;
        if (s[0][1]==2 && s[2][1]==1) return true;
        if (s[0][2]==1 && s[2][0]==2) return true;
        if (s[0][2]==2 && s[2][0]==1) return true;
        if (s[1][2]==1 && s[1][0]==2) return true;
        if (s[1][2]==2 && s[1][0]==1) return true;
    }
    return false;
}

void dfs(pair<int,int> pos, vector<vector<int>> state) {
    if (visited.count(make_pair(pos,state))) return;
    visited.insert(make_pair(pos,state));
    if (good(state)) {
        ans.insert(state);
        return;
    }

    int x=pos.first, y=pos.second;
    if (valid(x-1,y)) {
        int a = grid[x-1][y][0];
        if (a > 0) {
            int i=grid[x-1][y][1], j=grid[x-1][y][2];
            if (state[i][j] == -1) {
                state[i][j] = a;
                dfs({x-1,y}, state);
                state[i][j] = -1;
            } else dfs({x-1,y}, state);
        } else dfs({x-1,y}, state);
    }
    if (valid(x+1,y)) {
        int a = grid[x+1][y][0];
        if (a > 0) {
            int i=grid[x+1][y][1], j=grid[x+1][y][2];
            if (state[i][j] == -1) {
                state[i][j] = a;
                dfs({x+1,y}, state);
                state[i][j] = -1;
            } else dfs({x+1,y}, state);
        } else dfs({x+1,y}, state);
    }
    if (valid(x,y-1)) {
        int a = grid[x][y-1][0];
        if (a > 0) {
            int i=grid[x][y-1][1], j=grid[x][y-1][2];
            if (state[i][j] == -1) {
                state[i][j] = a;
                dfs({x,y-1}, state);
                state[i][j] = -1;
            } else dfs({x,y-1}, state);
        } else dfs({x,y-1}, state);
    }
    if (valid(x,y+1)) {
        int a = grid[x][y+1][0];
        if (a > 0) {
            int i=grid[x][y+1][1], j=grid[x][y+1][2];
            if (state[i][j] == -1) {
                state[i][j] = a;
                dfs({x,y+1}, state);
                state[i][j] = -1;
            } else dfs({x,y+1}, state);
        } else dfs({x,y+1}, state);
    }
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

    ans.clear();
    dfs(start, vector<vector<int>>(3,vector<int>(3,-1)));

    cout << ans.size() << '\n';
}