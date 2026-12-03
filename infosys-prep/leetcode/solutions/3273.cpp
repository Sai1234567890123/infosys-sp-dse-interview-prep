// LC 3273 Minimum Amount of Damage Dealt to Bob
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minDamage(int power, vector<int>& damage, vector<int>& health) {
        int n = damage.size();
        vector<long long> t(n);                      // seconds needed to kill enemy i
        for (int i = 0; i < n; i++) t[i] = (health[i] + power - 1) / power;
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        // exchange argument: a before b iff d[a]*t[b] > d[b]*t[a] (higher damage per second spent first)
        sort(idx.begin(), idx.end(), [&](int a, int b) { return damage[a] * t[b] > damage[b] * t[a]; });
        long long time = 0, total = 0;
        for (int i : idx) {
            time += t[i];                // enemy i dies at this second
            total += damage[i] * time;   // and hit Bob every second until then
        }
        return total;
    }
};
// ---- tests ----
// brute: DP over the remaining hits of every enemy (allows any interleaving of attacks)
long long brute(int power, vector<int>& d, vector<int>& h) {
    int n = d.size(); vector<int> t(n); for (int i = 0; i < n; i++) t[i] = (h[i] + power - 1) / power;
    map<vector<int>, long long> memo;
    function<long long(vector<int>&)> go = [&](vector<int>& st) -> long long {
        long long alive = 0; for (int i = 0; i < n; i++) if (st[i]) alive += d[i];
        if (!alive) return 0;
        auto it = memo.find(st); if (it != memo.end()) return it->second;
        long long best = LLONG_MAX;
        for (int i = 0; i < n; i++) if (st[i]) { st[i]--; best = min(best, go(st)); st[i]++; }
        return memo[st] = alive + best;
    };
    return go(t);
}
int main() {
    bool ok = true;
    vector<tuple<int, vector<int>, vector<int>, long long>> ex = {
        {4, {1,2,3,4}, {4,5,6,8}, 39}, {1, {1,1,1,1}, {1,2,3,4}, 20}, {8, {40}, {59}, 320}};
    for (auto& [p, d, h, e] : ex) { Solution s; if (s.minDamage(p, d, h) != e) { ok = false; cout << "FAIL 3273 example\n"; } }
    mt19937 rng(3273);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 5 + 1, p = rng() % 4 + 1; vector<int> d(n), h(n);
        for (int i = 0; i < n; i++) { d[i] = rng() % 10 + 1; h[i] = rng() % 12 + 1; }
        Solution s; if (s.minDamage(p, d, h) != brute(p, d, h)) { ok = false; cout << "FAIL 3273 brute\n"; }
    }
    if (ok) cout << "OK 3273\n";
}
