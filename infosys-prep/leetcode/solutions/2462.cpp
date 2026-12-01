// LC 2462 Total Cost to Hire K Workers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long totalCost(vector<int>& costs, int k, int candidates) {
        typedef pair<int,int> P;                      // (cost, index) -> ties break by smaller index
        priority_queue<P, vector<P>, greater<P>> pq;
        int n = costs.size(), l = 0, r = n - 1;
        // fill both windows; l and r never cross so no worker is pushed twice
        for (int c = 0; c < candidates && l <= r; c++) pq.push({costs[l], l}), l++;
        for (int c = 0; c < candidates && l <= r; c++) pq.push({costs[r], r}), r--;
        long long total = 0;
        while (k--) {
            auto [c, i] = pq.top(); pq.pop();
            total += c;
            if (l <= r) {                             // refill from the side we took from
                if (i < l) { pq.push({costs[l], l}); l++; }
                else       { pq.push({costs[r], r}); r--; }
            }
        }
        return total;
    }
};
// ---- tests ----
long long brute(vector<int> c, int k, int cand) {
    vector<pair<int,int>> a; for (int i = 0; i < (int)c.size(); i++) a.push_back({c[i], i});
    long long t = 0;
    while (k--) {
        int m = a.size(), best = -1;
        for (int j = 0; j < m; j++) if (j < cand || j >= m - cand)
            if (best < 0 || a[j].first < a[best].first) best = j;
        t += a[best].first; a.erase(a.begin() + best);
    }
    return t;
}
int main() {
    bool ok = true;
    { vector<int> a{17,12,10,2,7,2,11,20,8}; ok &= Solution().totalCost(a, 3, 4) == 11; }
    { vector<int> a{1,2,4,1}; ok &= Solution().totalCost(a, 3, 3) == 4; }
    mt19937 rng(2462);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 6;
        int k = 1 + rng() % n, cand = 1 + rng() % n;
        vector<int> b = a;
        if (Solution().totalCost(b, k, cand) != brute(a, k, cand)) { ok = false; cout << "FAIL 2462 brute\n"; }
    }
    cout << (ok ? "OK 2462" : "FAIL 2462") << "\n";
}
