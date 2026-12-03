// LC 502 IPO
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        vector<pair<int,int>> pr(n);                 // (capital needed, profit)
        for (int i = 0; i < n; i++) pr[i] = {capital[i], profits[i]};
        sort(pr.begin(), pr.end());
        priority_queue<int> avail;                   // profits of projects we can afford now
        int i = 0;
        while (k--) {
            while (i < n && pr[i].first <= w) avail.push(pr[i++].second);  // unlock affordable projects
            if (avail.empty()) break;                // nothing affordable: capital can't grow
            w += avail.top(); avail.pop();           // take the most profitable one
        }
        return w;
    }
};
// ---- tests ----
int brute(int k, int w, vector<int> p, vector<int> c) {
    // try every order of up to k distinct projects (tiny n)
    int n = p.size(), best = w;
    function<void(int,int,int)> go = [&](int left, int cur, int used) {
        best = max(best, cur);
        if (!left) return;
        for (int i = 0; i < n; i++) if (!(used >> i & 1) && c[i] <= cur) go(left - 1, cur + p[i], used | 1 << i);
    };
    go(k, w, 0);
    return best;
}
int main() {
    bool ok = true;
    { vector<int> p{1,2,3}, c{0,1,1}; ok &= Solution().findMaximizedCapital(2, 0, p, c) == 4; }
    { vector<int> p{1,2,3}, c{0,1,2}; ok &= Solution().findMaximizedCapital(3, 0, p, c) == 6; }
    mt19937 rng(5);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> p(n), c(n);
        for (int i = 0; i < n; i++) { p[i] = rng() % 6; c[i] = rng() % 10; }
        int k = 1 + rng() % 6, w = rng() % 4;
        if (Solution().findMaximizedCapital(k, w, p, c) != brute(k, w, p, c)) ok = false;
    }
    cout << (ok ? "OK 502" : "FAIL 502") << "\n";
}
