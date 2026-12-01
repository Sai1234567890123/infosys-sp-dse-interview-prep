// LC 1882 Process Tasks Using Servers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        typedef pair<int,int> P;                       // (weight, index)
        typedef tuple<long long,int,int> B;            // (free time, weight, index)
        priority_queue<P, vector<P>, greater<P>> freeQ; // lightest, then lowest index first
        priority_queue<B, vector<B>, greater<B>> busyQ; // earliest finishing first
        for (int i = 0; i < (int)servers.size(); i++) freeQ.push({servers[i], i});
        vector<int> ans(tasks.size());
        long long t = 0;                               // current time; never goes backwards
        for (int j = 0; j < (int)tasks.size(); j++) {
            t = max(t, (long long)j);                  // task j cannot start before second j
            if (freeQ.empty()) t = max(t, get<0>(busyQ.top())); // nothing free: wait for the next release
            while (!busyQ.empty() && get<0>(busyQ.top()) <= t) { // release every server free by time t
                auto [ft, w, i] = busyQ.top(); busyQ.pop();
                freeQ.push({w, i});
            }
            auto [w, i] = freeQ.top(); freeQ.pop();
            ans[j] = i;
            busyQ.push({t + tasks[j], w, i});
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int> s, vector<int> t) {
    int n = s.size(); vector<long long> fr(n, 0); vector<int> ans; long long cur = 0;
    for (int j = 0; j < (int)t.size(); j++) {
        long long now = j, mn = LLONG_MAX;
        for (int i = 0; i < n; i++) mn = min(mn, fr[i]);
        now = max(now, cur);
        now = max(now, mn);
        int best = -1;
        for (int i = 0; i < n; i++) if (fr[i] <= now && (best < 0 || s[i] < s[best])) best = i;
        ans.push_back(best); fr[best] = now + t[j]; cur = now;
    }
    return ans;
}
int main() {
    bool ok = true;
    vector<vector<int>> S = {{3,3,2},{5,1,4,3,2}}, T = {{1,2,3,2,1,2},{2,1,2,4,5,2,1}}, O = {{2,2,0,2,1,2},{1,4,1,4,1,3,2}};
    for (int i = 0; i < 2; i++) if (Solution().assignTasks(S[i], T[i]) != O[i]) { ok = false; cout << "FAIL 1882 ex" << i + 1 << "\n"; }
    mt19937 rng(1);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 4 + 1, m = rng() % 10 + 1; vector<int> s(n), t(m);
        for (auto& x : s) x = rng() % 4 + 1;
        for (auto& x : t) x = rng() % 6 + 1;
        if (Solution().assignTasks(s, t) != brute(s, t)) { ok = false; cout << "FAIL 1882 brute\n"; }
    }
    if (ok) cout << "OK 1882\n";
}
