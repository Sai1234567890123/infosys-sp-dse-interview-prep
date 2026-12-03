// LC 871 Minimum Number of Refueling Stops
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minRefuelStops(int target, int startFuel, vector<vector<int>>& stations) {
        priority_queue<int> passed;           // fuel of stations we drove past but did not use yet
        long long reach = startFuel;          // furthest position reachable so far
        int stops = 0, i = 0, n = stations.size();
        while (reach < target) {
            while (i < n && stations[i][0] <= reach) passed.push(stations[i++][1]);
            if (passed.empty()) return -1;    // stuck: no station within reach left to use
            reach += passed.top(); passed.pop();   // "retroactively" refuel at the biggest station passed
            stops++;
        }
        return stops;
    }
};
// ---- tests ----
int brute(int target, int fuel, vector<vector<int>>& st) { // every subset of stations, in order
    int n = st.size(), best = -1;
    for (int m = 0; m < (1 << n); m++) {
        long long f = fuel, pos = 0; bool good = true;
        for (int i = 0; i < n; i++) if (m >> i & 1) { f -= st[i][0] - pos; if (f < 0) { good = false; break; } pos = st[i][0]; f += st[i][1]; }
        if (good && f >= target - pos) { int c = __builtin_popcount(m); if (best < 0 || c < best) best = c; }
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> s1 = {}, s2 = {{10,100}}, s3 = {{10,60},{20,30},{30,30},{60,40}};
    if (Solution().minRefuelStops(1, 1, s1) != 0) { ok = false; cout << "FAIL 871 ex1\n"; }
    if (Solution().minRefuelStops(100, 1, s2) != -1) { ok = false; cout << "FAIL 871 ex2\n"; }
    if (Solution().minRefuelStops(100, 10, s3) != 2) { ok = false; cout << "FAIL 871 ex3\n"; }
    mt19937 rng(27);
    for (int t = 0; t < 400 && ok; t++) {
        int target = rng() % 50 + 2, n = rng() % 8; set<int> pos; while ((int)pos.size() < min(n, target - 1)) pos.insert(rng() % (target - 1) + 1);
        vector<vector<int>> st; for (int p : pos) st.push_back({p, (int)(rng() % 15 + 1)});
        int fuel = rng() % 20 + 1;
        if (Solution().minRefuelStops(target, fuel, st) != brute(target, fuel, st)) { ok = false; cout << "FAIL 871 brute\n"; }
    }
    if (ok) cout << "OK 871\n";
}
