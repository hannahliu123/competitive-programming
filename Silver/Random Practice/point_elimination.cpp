// USACO 2026 Third Contest, Silver
// Problem 3. Point Elimination

// ugh i messed up parities so that tripped me up

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int N; cin >> N;
        bool pos = true;
        vector<int> x(N);
        vector<int> y(N);
        map<int,int> cx, cy;
        for (int i=0; i < N; i++) {
            cin >> x[i] >> y[i];
            cx[x[i]]++;
            cy[y[i]]++;
        }

        int xadj = 0, xpairs = 0;
        int prevpair = -1, posxadj = 0;
        for (auto& [i, cnt] : cx) {
            if (cnt%2==1) {
                if (cx[i+1]==0) {
                    pos = false;
                    break;
                }
                cnt--;
                cx[i+1]--;
                xadj++;
            } if (cnt > 0) {
                xpairs += cnt/2;
                if (prevpair == i-1) {
                    int posadj = min(cx[i-1], cnt);
                    if (posadj%2==1) posadj--;
                    posxadj += posadj;
                    cnt -= posadj;
                }
                prevpair = i;
            }
        }

        int yadj = 0, ypairs = 0;
        prevpair = -1;
        int posyadj = 0;
        for (auto& [i, cnt] : cy) {
            if (cnt%2==1) {
                if (cy[i+1]==0) {
                    pos = false;
                    break;
                }
                cnt--;
                cy[i+1]--;
                yadj++;
            } if (cnt > 0) {
                ypairs += cnt/2;
                if (prevpair == i-1) {
                    int posadj = min(cy[i-1], cnt);
                    if (posadj%2==1) posadj--;
                    posyadj += posadj;
                    cnt -= posadj;
                }
                prevpair = i;
            }
        }

        if (!pos) {
            cout << "NO\n"; continue;
        }

        pos = false;
        for (int i=xadj; i <= min(N/2, xadj+posxadj); i+=2) {
            // try i x adj and (N/2)-i x pairs
            // thus i y pairs and (N/2)-i y adj
            int p=i, a=N/2-i;
            if (a>xpairs || a<xpairs-posxadj) continue;
            if ((a-yadj)%2==0 && a>=yadj && a<=yadj+posyadj && p<=ypairs && p>=ypairs-posyadj) {
                pos = true; break;
            }
        }

        if (!pos) cout << "NO\n";
        else cout << "YES\n";
    }
}