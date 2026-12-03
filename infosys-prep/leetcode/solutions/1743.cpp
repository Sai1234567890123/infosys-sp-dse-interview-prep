// LC 1743 Restore the Array From Adjacent Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> restoreArray(vector<vector<int>>& adjacentPairs) {
        unordered_map<int, vector<int>> adj;         // each value has 1 or 2 neighbours
        for (auto& p : adjacentPairs) { adj[p[0]].push_back(p[1]); adj[p[1]].push_back(p[0]); }
        int start = 0;
        for (auto& [v, nb] : adj) if (nb.size() == 1) { start = v; break; }   // an end of the chain
        int n = adjacentPairs.size() + 1;
        vector<int> res{start};
        int prev = INT_MIN, cur = start;
        while ((int)res.size() < n) {
            auto& nb = adj[cur];
            int nxt = (nb[0] != prev) ? nb[0] : nb[1];  // go to the neighbour we did not come from
            res.push_back(nxt);
            prev = cur; cur = nxt;
        }
        return res;
    }
};
// ---- tests ----
bool valid(vector<vector<int>> pairs, vector<int> r) {
    if (r.size() != pairs.size() + 1) return false;
    multiset<pair<int,int>> a, b;
    for (auto& p : pairs) a.insert({min(p[0],p[1]), max(p[0],p[1])});
    for (size_t i = 0; i + 1 < r.size(); i++) b.insert({min(r[i],r[i+1]), max(r[i],r[i+1])});
    return a == b && set<int>(r.begin(), r.end()).size() == r.size();
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{2,1},{3,4},{3,2}}; ok &= valid(p, Solution().restoreArray(p)); }
    { vector<vector<int>> p{{4,-2},{1,4},{-3,1}}; ok &= valid(p, Solution().restoreArray(p)); }
    { vector<vector<int>> p{{100000,-100000}}; ok &= valid(p, Solution().restoreArray(p)); }
    mt19937 rng(5);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 10; vector<int> v(41); iota(v.begin(), v.end(), -20); shuffle(v.begin(), v.end(), rng);
        v.resize(n); vector<vector<int>> p;
        for (int i = 0; i + 1 < n; i++) { if (rng() % 2) p.push_back({v[i], v[i+1]}); else p.push_back({v[i+1], v[i]}); }
        shuffle(p.begin(), p.end(), rng);
        if (!valid(p, Solution().restoreArray(p))) ok = false;
    }
    cout << (ok ? "OK 1743" : "FAIL 1743") << "\n";
}
