// LC 1675 Minimize Deviation in Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDeviation(vector<int>& nums) {
        // Odd x can only go up once (to 2x); even x can only go down.
        // So start every number at its MAXIMUM, then only ever shrink the current largest.
        priority_queue<int> pq;
        int mn = INT_MAX;
        for (int x : nums) {
            if (x % 2) x *= 2;
            pq.push(x); mn = min(mn, x);
        }
        int best = INT_MAX;
        while (true) {
            int top = pq.top(); pq.pop();
            best = min(best, top - mn);          // deviation of the current configuration
            if (top % 2) break;                  // largest is odd: it cannot shrink, we are done
            top /= 2;                            // halving the max is the only move that can help
            mn = min(mn, top);
            pq.push(top);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    vector<vector<int>> opt;
    for (int x : a) { vector<int> o; if (x % 2) { o = {x, 2 * x}; } else { int y = x; o.push_back(y); while (y % 2 == 0) { y /= 2; o.push_back(y); } } opt.push_back(o); }
    int best = INT_MAX, n = a.size(); vector<int> idx(n, 0);
    while (true) {
        int mx = INT_MIN, mn = INT_MAX; for (int i = 0; i < n; i++) { mx = max(mx, opt[i][idx[i]]); mn = min(mn, opt[i][idx[i]]); }
        best = min(best, mx - mn);
        int i = 0; while (i < n && ++idx[i] == (int)opt[i].size()) { idx[i] = 0; i++; }
        if (i == n) break;
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3,4},{4,1,5,20,3},{2,10,8}}; vector<int> out = {1,3,3};
    for (int i = 0; i < 3; i++) if (Solution().minimumDeviation(in[i]) != out[i]) { ok = false; cout << "FAIL 1675 ex" << i + 1 << "\n"; }
    mt19937 rng(6);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 5 + 2; vector<int> a(n); for (auto& x : a) x = rng() % 100 + 1;
        if (Solution().minimumDeviation(a) != brute(a)) { ok = false; cout << "FAIL 1675 brute\n"; }
    }
    if (ok) cout << "OK 1675\n";
}
