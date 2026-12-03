// LC 3594 Minimum Time to Transport All Individuals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double minTime(int n, int k, int m, vector<int>& time, vector<double>& mul) {
        int full = (1 << n) - 1;
        vector<int> mx(1 << n, 0);                 // slowest person in each group
        for (int s = 1; s <= full; s++) {
            int low = __builtin_ctz(s);
            mx[s] = max(mx[s & (s - 1)], time[low]);
        }
        // state: mask = people already at the destination, stage, side of the boat (0 = base, 1 = destination)
        auto id = [&](int mask, int st, int side) { return ((mask * m) + st) * 2 + side; };
        vector<double> dist((full + 1) * m * 2, 1e18);
        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> pq;
        dist[id(0, 0, 0)] = 0;
        pq.push({0, id(0, 0, 0)});
        while (!pq.empty()) {                      // Dijkstra: all trip times are positive
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            int side = u % 2, st = (u / 2) % m, mask = u / 2 / m;
            if (mask == full) return d;            // everyone is across (boat is at the destination)
            auto relax = [&](int nmask, int nside, double t) {
                int nst = (st + (int)floor(t)) % m;      // stage advances by floor(trip time)
                int v = id(nmask, nst, nside);
                if (d + t < dist[v]) { dist[v] = d + t; pq.push({d + t, v}); }
            };
            if (side == 0) {                       // send a group of 1..k people from the base
                int rest = full ^ mask;
                for (int g = rest; g; g = (g - 1) & rest)
                    if (__builtin_popcount(g) <= k) relax(mask | g, 1, mx[g] * mul[st]);
            } else {                               // one person rows the boat back
                for (int i = 0; i < n; i++)
                    if (mask >> i & 1) relax(mask ^ (1 << i), 0, time[i] * mul[st]);
            }
        }
        return -1.0;                               // e.g. k = 1 with n > 1 can never finish
    }
};
// ---- tests ----
// brute: Bellman-Ford style relaxation over the explicit state graph
double brute(int n, int k, int m, vector<int> time, vector<double> mul) {
    int full = (1 << n) - 1;
    map<tuple<int,int,int>, double> d; d[{0, 0, 0}] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        auto cur = d;
        for (auto &[s, dv] : cur) {
            auto [mask, st, side] = s;
            if (mask == full && side == 1) continue;
            vector<pair<int, double>> moves;  // (new mask, time)
            if (side == 0) { for (int g = 1; g <= full; g++) if (!(g & mask) && __builtin_popcount(g) <= k) { int mx = 0; for (int i = 0; i < n; i++) if (g >> i & 1) mx = max(mx, time[i]); moves.push_back({mask | g, mx * mul[st]}); } }
            else for (int i = 0; i < n; i++) if (mask >> i & 1) moves.push_back({mask ^ (1 << i), time[i] * mul[st]});
            for (auto [nm, t] : moves) {
                tuple<int,int,int> ns{nm, (st + (int)floor(t)) % m, 1 - side};
                if (!d.count(ns) || dv + t < d[ns] - 1e-9) { d[ns] = dv + t; changed = true; }
            }
        }
    }
    double best = 1e18;
    for (int st = 0; st < m; st++) if (d.count({full, st, 1})) best = min(best, d[{full, st, 1}]);
    return best > 1e17 ? -1.0 : best;
}
int main() {
    bool ok = true;
    auto near = [](double a, double b) { return fabs(a - b) < 1e-6; };
    { vector<int> t{5}; vector<double> mu{1.0,1.3}; if (!near(Solution().minTime(1, 1, 2, t, mu), 5.0)) ok = false; }
    { vector<int> t{2,5,8}; vector<double> mu{1.0,1.5,0.75}; if (!near(Solution().minTime(3, 2, 3, t, mu), 14.5)) ok = false; }
    { vector<int> t{10,10}; vector<double> mu{2.0,2.0}; if (!near(Solution().minTime(2, 1, 2, t, mu), -1.0)) ok = false; }
    mt19937 rng(79);
    for (int it = 0; it < 200 && ok; it++) {
        int n = 1 + rng() % 4, k = 1 + rng() % 3, m = 1 + rng() % 4;
        vector<int> t(n); for (auto &x : t) x = 1 + rng() % 20;
        vector<double> mu(m); for (auto &x : mu) x = (50 + rng() % 151) / 100.0;
        double e = brute(n, k, m, t, mu), r = Solution().minTime(n, k, m, t, mu);
        if (!near(e, r)) { ok = false; cout << "mismatch " << e << " " << r << "\n"; }
    }
    cout << (ok ? "OK 3594" : "FAIL 3594") << "\n";
}
