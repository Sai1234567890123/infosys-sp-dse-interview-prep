// LC 1733 Minimum Number of People to Teach
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTeachings(int n, vector<vector<int>>& languages, vector<vector<int>>& friendships) {
        int m = languages.size();
        vector<vector<char>> knows(m + 1, vector<char>(n + 1, 0));
        for (int u = 0; u < m; u++) for (int l : languages[u]) knows[u + 1][l] = 1;
        // users who are in at least one friendship that cannot talk yet
        vector<char> needy(m + 1, 0);
        for (auto &f : friendships) {
            int u = f[0], v = f[1]; bool common = false;
            for (int l : languages[u - 1]) if (knows[v][l]) { common = true; break; }
            if (!common) needy[u] = needy[v] = 1;
        }
        // pick the language already known by the most needy users; teach it to the rest of them
        int needyCount = 0; vector<int> cnt(n + 1, 0);
        for (int u = 1; u <= m; u++) if (needy[u]) {
            needyCount++;
            for (int l : languages[u - 1]) cnt[l]++;
        }
        return needyCount - *max_element(cnt.begin(), cnt.end());
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& langs, const vector<vector<int>>& fr) {
    int m = langs.size(), best = INT_MAX;
    for (int L = 1; L <= n; L++) for (int mask = 0; mask < (1 << m); mask++) {
        vector<set<int>> k(m); for (int u = 0; u < m; u++) { k[u] = set<int>(langs[u].begin(), langs[u].end()); if (mask >> u & 1) k[u].insert(L); }
        bool good = true;
        for (auto &f : fr) { bool c = false; for (int l : k[f[0]-1]) if (k[f[1]-1].count(l)) c = true; if (!c) good = false; }
        if (good) best = min(best, __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> L{{1},{2},{1,2}}, F{{1,2},{1,3},{2,3}}; ok &= Solution().minimumTeachings(2, L, F) == 1; }
    { vector<vector<int>> L{{2},{1,3},{1,2},{3}}, F{{1,4},{1,2},{3,4},{2,3}}; ok &= Solution().minimumTeachings(3, L, F) == 2; }
    if (!ok) cout << "FAIL 1733 example\n";
    mt19937 rng(31);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 3, m = 2 + rng() % 5; vector<vector<int>> L(m), F;
        for (auto &v : L) { for (int l = 1; l <= n; l++) if (rng() % 3 == 0) v.push_back(l); if (v.empty()) v.push_back(1 + rng() % n); }
        for (int u = 1; u <= m; u++) for (int v = u + 1; v <= m; v++) if (rng() % 2) F.push_back({u, v});
        if (F.empty()) F.push_back({1, 2});
        if (Solution().minimumTeachings(n, L, F) != brute(n, L, F)) { ok = false; cout << "FAIL 1733 brute\n"; }
    }
    if (ok) cout << "OK 1733\n";
}
