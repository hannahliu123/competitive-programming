// USACO 2022 February Contest, Silver
// Problem 3. Email Filing

// we're restricted by only being able to scroll down. for the folders we can only go down
// but for emails, once we get to the bottom, we can go up as we eliminate emails. This 
// makes a greedy simulation w/ two pointers very feasible. Before we shift our folder
// window start from i to i+1, we have to make sure all possible emails belonging in folder
// i have been placed there because there is NO going back. If there emails above the
// current window, we must go to the bottom and "scroll up". Otherwise, we need to scroll
// until the current window captures the last email belonging in i. We can directly simulate
// scrolling through 2N emails and M folders.

// while we haven't filed all emails, try to file everything possible in the current window.
// if there's more of the current file remaining (unfiled), advance the email window and
// keep track of skipped emails for later when "scrolling up" until we process all of the
// topmost files. If we get to the bottom of the emails, we start pulling items from the
// skipped vector until we can no longer remove emails.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int M, N, K; cin >> M >> N >> K;
        vector<int> f(N);
        vector<int> rem(M+1); // remaining emails belonging in folder i
        for (auto& i : f) {
            cin >> i; rem[i]++;
        }

        int L=1, R=K;   // file window
        set<pair<int,int>> ewin{};  // (email, file)
        set<pair<int,int>> fwin{};  // (file, email)
        int e = 0;      // next ending email index
        bool pos = true;
        vector<pair<int,int>> skipped{};    // email, file

        while (R <= M && pos) {
            // see if current email window has file R (newly added file)
            auto it = fwin.lower_bound({R,-1});
            while (it != fwin.end()) {
                pair<int,int> p = *it;
                if (p.first != R) break;
                ewin.erase({p.second,p.first});
                rem[R]--;
                it = fwin.erase(it);
            }

            // fill the window
            while (ewin.size() < K) {
                if (e < N) {    // add email e
                    int email = e+1, file = f[e];
                    if (file < L || file > R) {
                        ewin.insert({email,file});
                        fwin.insert({file,email});
                    } else rem[file]--;
                    e++;
                } else {    // go to skipped
                    if (skipped.empty()) break;

                    pair<int,int> p = skipped.back();
                    int email = p.first, file = p.second;
                    if (file < L || file > R) {
                        ewin.insert(p);
                        fwin.insert({file,email});
                    } else rem[file]--;
                    skipped.pop_back();
                }
            }

            while (rem[L] > 0) {
                if (e < N) {    // skip and process email e
                    int email = e+1, file = f[e];
                    if (ewin.size() == K) {     // must skip an email
                        pair<int,int> p = *(ewin.begin());
                        ewin.erase(p);
                        fwin.erase({p.second, p.first});
                        skipped.push_back(p);
                    }
                    if (file < L || file > R) {
                        ewin.insert({email,file});
                        fwin.insert({file,email});
                    } else rem[file]--;
                    e++;
                } else {    // impossible: window is full and can't be reduced
                    pos = false; break;
                }
            }

            L++; R++;
        }
        
        cout << (pos? "YES\n" : "NO\n");
    }
}