// LC 1503 Last Moment Before All Ants Fall Out of a Plank
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getLastMoment(int n, vector<int>& left, vector<int>& right) {
        // two ants bouncing off each other look exactly like two ants passing through,
        // so each ant simply walks straight to its end
        int ans = 0;
        for (int p : left) ans = max(ans, p);          // left-movers need p seconds
        for (int p : right) ans = max(ans, n - p);     // right-movers need n - p seconds
        return ans;
    }
};
// ---- tests ----
int brute(int n, vector<int>& L, vector<int>& R) {      // real bouncing simulation in half-unit steps
    vector<pair<int,int>> ants;                          // (2*position, direction)
    for (int p : L) ants.push_back({2 * p, -1});
    for (int p : R) ants.push_back({2 * p, 1});
    int t = 0, last = 0;                                 // t in half seconds
    while (true) {
        vector<pair<int,int>> keep;
        for (auto& a : ants) { if ((a.first == 0 && a.second < 0) || (a.first == 2 * n && a.second > 0)) last = t; else keep.push_back(a); }
        ants = keep;
        if (ants.empty()) return last / 2;
        for (auto& a : ants) a.first += a.second;
        t++;
        map<int, vector<int>> at; for (int i = 0; i < (int)ants.size(); i++) at[ants[i].first].push_back(i);
        for (auto& [p, v] : at) if (v.size() == 2) { swap(ants[v[0]].second, ants[v[1]].second); }
    }
}
int main() {
    bool ok = true;
    { vector<int> l{4,3}, r{0,1}; ok &= Solution().getLastMoment(4, l, r) == 4; }
    { vector<int> l{}, r{0,1,2,3,4,5,6,7}; ok &= Solution().getLastMoment(7, l, r) == 7; }
    { vector<int> l{0,1,2,3,4,5,6,7}, r{}; ok &= Solution().getLastMoment(7, l, r) == 7; }
    if (!ok) cout << "FAIL 1503 examples\n";
    mt19937 rng(1503);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> l, r;
        for (int p = 0; p <= n; p++) { int c = rng() % 3; if (c == 1) l.push_back(p); else if (c == 2) r.push_back(p); }
        if (l.empty() && r.empty()) r.push_back(0);
        if (Solution().getLastMoment(n, l, r) != brute(n, l, r)) { ok = false; cout << "FAIL 1503 brute\n"; }
    }
    cout << (ok ? "OK 1503" : "FAIL 1503") << "\n";
}
