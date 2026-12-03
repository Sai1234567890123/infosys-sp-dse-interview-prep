// LC 1722 Minimize Hamming Distance After Swap Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }   // path halving
public:
    int minimumHammingDistance(vector<int>& source, vector<int>& target, vector<vector<int>>& allowedSwaps) {
        int n = source.size();
        par.resize(n); iota(par.begin(), par.end(), 0);
        for (auto& s : allowedSwaps) par[find(s[0])] = find(s[1]);   // indices in one component can be permuted freely
        unordered_map<int, unordered_map<int, int>> cnt;   // component root -> multiset of source values
        for (int i = 0; i < n; i++) cnt[find(i)][source[i]]++;
        int dist = 0;
        for (int i = 0; i < n; i++) {
            auto& c = cnt[find(i)];
            auto it = c.find(target[i]);
            if (it != c.end() && it->second > 0) it->second--;   // a matching value can be moved here
            else dist++;
        }
        return dist;
    }
};
// ---- tests ----
int brute(vector<int> src, vector<int>& tgt, vector<vector<int>>& sw) {   // BFS over all reachable arrays
    set<vector<int>> seen{src}; queue<vector<int>> q; q.push(src); int best = INT_MAX;
    while (!q.empty()) {
        auto a = q.front(); q.pop(); int d = 0; for (size_t i = 0; i < a.size(); i++) d += a[i] != tgt[i]; best = min(best, d);
        for (auto& s : sw) { auto b = a; swap(b[s[0]], b[s[1]]); if (seen.insert(b).second) q.push(b); }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> s{1,2,3,4}, t{2,1,4,5}; vector<vector<int>> w{{0,1},{2,3}}; ok &= Solution().minimumHammingDistance(s, t, w) == 1; }
    { vector<int> s{1,2,3,4}, t{1,3,2,4}; vector<vector<int>> w{}; ok &= Solution().minimumHammingDistance(s, t, w) == 2; }
    { vector<int> s{5,1,2,4,3}, t{1,5,4,2,3}; vector<vector<int>> w{{0,4},{4,2},{1,3},{1,4}}; ok &= Solution().minimumHammingDistance(s, t, w) == 0; }
    mt19937 rng(97);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> s(n), t(n); for (auto& x : s) x = 1 + rng() % 3;
        for (auto& x : t) x = 1 + rng() % 3;
        vector<vector<int>> w; int k = n > 1 ? rng() % 5 : 0;
        for (int i = 0; i < k; i++) { int a = rng() % n, b = rng() % n; if (a != b) w.push_back({a, b}); }
        if (Solution().minimumHammingDistance(s, t, w) != brute(s, t, w)) ok = false;
    }
    cout << (ok ? "OK 1722" : "FAIL 1722") << "\n";
}
