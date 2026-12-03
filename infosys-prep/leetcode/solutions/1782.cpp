// LC 1782 Count Pairs Of Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countPairs(int n, vector<vector<int>>& edges, vector<int>& queries) {
        vector<int> deg(n + 1, 0);
        unordered_map<long long, int> shared;            // (u,v), u<v -> number of parallel edges
        for (auto& e : edges) {
            int u = min(e[0], e[1]), v = max(e[0], e[1]);
            deg[u]++; deg[v]++;
            shared[(long long)u * (n + 1) + v]++;
        }
        vector<int> sorted(deg.begin() + 1, deg.end());
        sort(sorted.begin(), sorted.end());
        vector<int> res;
        for (int q : queries) {
            long long cnt = 0;
            int l = 0, r = n - 1;
            while (l < r) {                              // pairs with deg[a] + deg[b] > q
                if (sorted[l] + sorted[r] > q) { cnt += r - l; r--; }   // all l..r-1 pair with r
                else l++;
            }
            for (auto& [key, c] : shared) {              // connected pairs: incident = deg sum - c
                int u = key / (n + 1), v = key % (n + 1);
                int s = deg[u] + deg[v];
                if (s > q && s - c <= q) cnt--;          // was counted, but real value is too small
            }
            res.push_back((int)cnt);
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>> edges, vector<int> queries) {
    vector<int> res;
    for (int q : queries) {
        int cnt = 0;
        for (int a = 1; a <= n; a++) for (int b = a + 1; b <= n; b++) {
            int inc = 0; for (auto& e : edges) if (e[0] == a || e[1] == a || e[0] == b || e[1] == b) inc++;
            if (inc > q) cnt++;
        }
        res.push_back(cnt);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2},{2,4},{1,3},{2,3},{2,1}}; vector<int> q{2,3};
      ok &= Solution().countPairs(4, e, q) == vector<int>({6,5}); }
    { vector<vector<int>> e{{1,5},{1,5},{3,4},{2,5},{1,3},{5,1},{2,3},{2,5}}; vector<int> q{1,2,3,4,5};
      ok &= Solution().countPairs(5, e, q) == vector<int>({10,10,9,8,6}); }
    mt19937 rng(11);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 7, m = 1 + rng() % 12;
        vector<vector<int>> e;
        for (int i = 0; i < m; i++) { int u = 1 + rng() % n, v = 1 + rng() % n; if (u == v) v = u % n + 1; e.push_back({u, v}); }
        vector<int> q; for (int i = 0; i < 4; i++) q.push_back(rng() % m);
        if (Solution().countPairs(n, e, q) != brute(n, e, q)) ok = false;
    }
    cout << (ok ? "OK 1782" : "FAIL 1782") << "\n";
}
