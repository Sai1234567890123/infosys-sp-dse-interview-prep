// LC 2508 Add Edges to Make Degrees of All Nodes Even
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPossible(int n, vector<vector<int>>& edges) {
        vector<unordered_set<int>> adj(n + 1);
        for (auto& e : edges) { adj[e[0]].insert(e[1]); adj[e[1]].insert(e[0]); }
        vector<int> odd;
        for (int v = 1; v <= n; v++) if (adj[v].size() % 2) odd.push_back(v);
        auto free = [&](int a, int b) { return !adj[a].count(b); };   // edge a-b can still be added
        // each new edge fixes the parity of its two ends, so at most 4 odd nodes can be fixed
        if (odd.empty()) return true;
        if (odd.size() == 2) {
            int a = odd[0], b = odd[1];
            if (free(a, b)) return true;                 // connect them directly
            for (int c = 1; c <= n; c++)                 // or both connect to an even node c (+2 keeps c even)
                if (c != a && c != b && free(a, c) && free(b, c)) return true;
            return false;
        }
        if (odd.size() == 4) {
            int a = odd[0], b = odd[1], c = odd[2], d = odd[3];
            return (free(a, b) && free(c, d)) || (free(a, c) && free(b, d)) || (free(a, d) && free(b, c));
        }
        return false;                                    // 1, 3 are impossible; 6+ need 3+ edges
    }
};
// ---- tests ----
bool brute(int n, vector<vector<int>> edges) {
    set<pair<int,int>> has; vector<int> deg(n + 1, 0);
    for (auto& e : edges) { has.insert({min(e[0], e[1]), max(e[0], e[1])}); deg[e[0]]++; deg[e[1]]++; }
    vector<pair<int,int>> cand; for (int a = 1; a <= n; a++) for (int b = a + 1; b <= n; b++) if (!has.count({a, b})) cand.push_back({a, b});
    auto even = [&](vector<int> d) { for (int v = 1; v <= n; v++) if (d[v] % 2) return false; return true; };
    if (even(deg)) return true;
    for (size_t i = 0; i < cand.size(); i++) {
        auto d = deg; d[cand[i].first]++; d[cand[i].second]++; if (even(d)) return true;
        for (size_t j = i + 1; j < cand.size(); j++) { auto d2 = d; d2[cand[j].first]++; d2[cand[j].second]++; if (even(d2)) return true; }
    }
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2},{2,3},{3,4},{4,2},{1,4},{2,5}}; ok &= Solution().isPossible(5, e) == true; }
    { vector<vector<int>> e{{1,2},{3,4}}; ok &= Solution().isPossible(4, e) == true; }
    { vector<vector<int>> e{{1,2},{1,3},{1,4}}; ok &= Solution().isPossible(4, e) == false; }
    mt19937 rng(38);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 5; vector<vector<int>> e; set<pair<int,int>> s;
        for (int a = 1; a <= n; a++) for (int b = a + 1; b <= n; b++) if (rng() % 2) { e.push_back({a, b}); }
        if (e.size() < 2) continue;
        if (Solution().isPossible(n, e) != brute(n, e)) ok = false;
    }
    cout << (ok ? "OK 2508" : "FAIL 2508") << "\n";
}
