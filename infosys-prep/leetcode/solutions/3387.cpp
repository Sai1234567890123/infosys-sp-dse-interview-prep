// LC 3387 Maximize Amount After Two Days of Conversions
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // amount of every reachable currency when we start with 1.0 of `src`
    // (each day's graph has no contradictions, so any path gives the same rate)
    unordered_map<string, double> reach(const string& src, vector<vector<string>>& pairs, vector<double>& rates) {
        unordered_map<string, vector<pair<string, double>>> g;
        for (int i = 0; i < (int)pairs.size(); i++) {
            g[pairs[i][0]].push_back({pairs[i][1], rates[i]});        // forward: * rate
            g[pairs[i][1]].push_back({pairs[i][0], 1.0 / rates[i]});  // backward: / rate
        }
        unordered_map<string, double> amt; amt[src] = 1.0;
        vector<string> st{src};
        while (!st.empty()) {                                          // DFS from src
            string u = st.back(); st.pop_back();
            for (auto& [v, r] : g[u]) if (!amt.count(v)) { amt[v] = amt[u] * r; st.push_back(v); }
        }
        return amt;
    }
public:
    double maxAmount(string initialCurrency, vector<vector<string>>& pairs1, vector<double>& rates1, vector<vector<string>>& pairs2, vector<double>& rates2) {
        auto day1 = reach(initialCurrency, pairs1, rates1);   // best (only) amount of c after day 1
        auto day2 = reach(initialCurrency, pairs2, rates2);   // 1 initial -> day2[c] of c on day 2
        double best = 1.0;
        for (auto& [c, a] : day1)
            if (day2.count(c)) best = max(best, a / day2[c]);   // convert c back to initial on day 2
        return best;
    }
};
// ---- tests ----
// brute: relax "max amount of each currency" repeatedly (Bellman-Ford style), day 1 then day 2
double brute(string init, vector<vector<string>>& p1, vector<double>& r1, vector<vector<string>>& p2, vector<double>& r2) {
    map<string, double> amt; amt[init] = 1.0;
    auto run = [&](vector<vector<string>>& p, vector<double>& r) {
        for (int round = 0; round < 30; round++)
            for (int i = 0; i < (int)p.size(); i++) {
                if (amt.count(p[i][0])) amt[p[i][1]] = max(amt[p[i][1]], amt[p[i][0]] * r[i]);
                if (amt.count(p[i][1])) amt[p[i][0]] = max(amt[p[i][0]], amt[p[i][1]] / r[i]);
            }
    };
    run(p1, r1); run(p2, r2); return amt[init];
}
bool near(double a, double b) { return fabs(a - b) <= 1e-6 * max(1.0, fabs(b)); }
int main() {
    bool ok = true;
    { vector<vector<string>> p1{{"EUR","USD"},{"USD","JPY"}}, p2{{"JPY","USD"},{"USD","CHF"},{"CHF","EUR"}};
      vector<double> r1{2.0,3.0}, r2{4.0,5.0,6.0}; ok &= near(Solution().maxAmount("EUR", p1, r1, p2, r2), 720.0); }
    { vector<vector<string>> p1{{"NGN","EUR"}}, p2{{"NGN","EUR"}}; vector<double> r1{9.0}, r2{6.0};
      ok &= near(Solution().maxAmount("NGN", p1, r1, p2, r2), 1.5); }
    { vector<vector<string>> p1{{"USD","EUR"}}, p2{{"EUR","JPY"}}; vector<double> r1{1.0}, r2{10.0};
      ok &= near(Solution().maxAmount("USD", p1, r1, p2, r2), 1.0); }
    mt19937 rng(11);
    vector<string> names{"A","B","C","D","E","F","G"};
    auto forest = [&](vector<vector<string>>& p, vector<double>& r) {   // random forest => no contradictions
        vector<int> perm(7); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        int m = 1 + rng() % 6;
        for (int v = 1; v <= m; v++) {
            if (rng() % 4 == 0) continue;
            int u = rng() % v; string a = names[perm[u]], b = names[perm[v]];
            if (rng() % 2) swap(a, b);
            p.push_back({a, b}); r.push_back(1.0 + (rng() % 90) / 10.0);
        }
        if (p.empty()) { p.push_back({names[perm[0]], names[perm[1]]}); r.push_back(2.0); }
    };
    for (int it = 0; it < 400 && ok; it++) {
        vector<vector<string>> p1, p2; vector<double> r1, r2; forest(p1, r1); forest(p2, r2);
        string init = names[rng() % 7];
        if (!near(Solution().maxAmount(init, p1, r1, p2, r2), brute(init, p1, r1, p2, r2))) ok = false;
    }
    cout << (ok ? "OK 3387" : "FAIL 3387") << "\n";
}
