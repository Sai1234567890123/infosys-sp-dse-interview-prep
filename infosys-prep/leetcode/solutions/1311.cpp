// LC 1311 Get Watched Videos by Your Friends
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> watchedVideosByFriends(vector<vector<string>>& watchedVideos, vector<vector<int>>& friends, int id, int level) {
        int n = friends.size();
        vector<bool> seen(n, false);
        vector<int> cur = {id};                       // current BFS layer
        seen[id] = true;
        for (int d = 0; d < level; d++) {             // move out one layer at a time
            vector<int> nxt;
            for (int u : cur) for (int v : friends[u])
                if (!seen[v]) { seen[v] = true; nxt.push_back(v); }
            cur = nxt;
        }
        unordered_map<string, int> freq;              // videos watched by people at exactly this distance
        for (int u : cur) for (auto& v : watchedVideos[u]) freq[v]++;
        vector<pair<int,string>> items;
        for (auto& [name, f] : freq) items.push_back({f, name});
        sort(items.begin(), items.end());             // by frequency, then name
        vector<string> res;
        for (auto& p : items) res.push_back(p.second);
        return res;
    }
};
// ---- tests ----
vector<string> brute(vector<vector<string>> wv, vector<vector<int>> fr, int id, int level) {
    int n = fr.size(); const int INF = 1e9; vector<vector<int>> d(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) { d[i][i] = 0; for (int j : fr[i]) d[i][j] = 1; }
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    map<string, int> f; for (int u = 0; u < n; u++) if (d[id][u] == level) for (auto& v : wv[u]) f[v]++;
    vector<string> r; for (auto& p : f) r.push_back(p.first);
    stable_sort(r.begin(), r.end(), [&](const string& a, const string& b) { return f[a] < f[b]; });
    return r;
}
int main() {
    bool ok = true;
    vector<vector<string>> wv{{"A","B"},{"C"},{"B","C"},{"D"}};
    vector<vector<int>> fr{{1,2},{0,3},{0,3},{1,2}};
    ok &= Solution().watchedVideosByFriends(wv, fr, 0, 1) == vector<string>({"B","C"});
    ok &= Solution().watchedVideosByFriends(wv, fr, 0, 2) == vector<string>({"D"});
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 7; vector<vector<int>> f(n); vector<vector<string>> w(n);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) { f[i].push_back(j); f[j].push_back(i); }
        for (auto& v : w) { int c = 1 + rng() % 3; for (int t = 0; t < c; t++) v.push_back(string(1, 'A' + rng() % 5)); }
        int id = rng() % n, lv = 1 + rng() % (n - 1);
        if (Solution().watchedVideosByFriends(w, f, id, lv) != brute(w, f, id, lv)) ok = false;
    }
    cout << (ok ? "OK 1311" : "FAIL 1311") << "\n";
}
