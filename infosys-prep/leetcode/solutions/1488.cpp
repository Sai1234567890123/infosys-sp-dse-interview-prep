// LC 1488 Avoid Flood in The City
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> avoidFlood(vector<int>& rains) {
        int n = rains.size();
        vector<int> ans(n, 1);                     // unused dry days: drying any lake (here lake 1) is harmless
        unordered_map<int, int> lastRain;          // lake -> day it last filled
        set<int> dryDays;                          // dry days not yet assigned
        for (int i = 0; i < n; i++) {
            if (rains[i] == 0) { dryDays.insert(i); continue; }
            ans[i] = -1;
            int lake = rains[i];
            auto it = lastRain.find(lake);
            if (it != lastRain.end()) {
                // lake is full: dry it on the EARLIEST free dry day after it filled,
                // keeping later dry days for lakes that may need them
                auto d = dryDays.upper_bound(it->second);
                if (d == dryDays.end()) return {};  // no dry day in between -> flood
                ans[*d] = lake;
                dryDays.erase(d);
            }
            lastRain[lake] = i;
        }
        return ans;
    }
};
// ---- tests ----
bool validAns(const vector<int>& rains, const vector<int>& ans) {
    if (ans.size() != rains.size()) return false;
    set<int> full;
    for (size_t i = 0; i < rains.size(); i++) {
        if (rains[i] > 0) { if (ans[i] != -1 || full.count(rains[i])) return false; full.insert(rains[i]); }
        else { if (ans[i] < 1) return false; full.erase(ans[i]); }
    }
    return true;
}
bool feasible(const vector<int>& r, size_t i, set<int>& full) {   // try every drying choice
    if (i == r.size()) return true;
    if (r[i] > 0) { if (full.count(r[i])) return false; full.insert(r[i]); bool res = feasible(r, i + 1, full); full.erase(r[i]); return res; }
    if (feasible(r, i + 1, full)) return true;
    for (int lake : vector<int>(full.begin(), full.end())) { full.erase(lake); bool res = feasible(r, i + 1, full); full.insert(lake); if (res) return true; }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> r{1,2,3,4}; ok &= Solution().avoidFlood(r) == vector<int>({-1,-1,-1,-1}); }
    { vector<int> r{1,2,0,0,2,1}; ok &= validAns(r, Solution().avoidFlood(r)); }
    { vector<int> r{1,2,0,1,2}; ok &= Solution().avoidFlood(r).empty(); }
    mt19937 rng(71);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> r(n); for (auto& x : r) x = (rng() % 3 == 0) ? 0 : 1 + rng() % 4;
        auto got = Solution().avoidFlood(r); set<int> full; bool can = feasible(r, 0, full);
        if (can ? !validAns(r, got) : !got.empty()) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1488" : "FAIL 1488") << "\n";
}
