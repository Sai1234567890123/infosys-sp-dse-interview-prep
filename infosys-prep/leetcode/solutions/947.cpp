// LC 947 Most Stones Removed with Same Row or Column
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_map<int, int> parent;
    int find(int x) {
        if (!parent.count(x)) parent[x] = x;
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }   // path halving
        return x;
    }
public:
    int removeStones(vector<vector<int>>& stones) {
        // a stone links its row node x and its column node y (columns shifted by 10001 to stay distinct)
        for (auto& st : stones) parent[find(st[0])] = find(st[1] + 10001);
        unordered_set<int> roots;
        for (auto& st : stones) roots.insert(find(st[0]));
        // every connected group can be removed down to one stone: answer = n - #groups
        return (int)stones.size() - (int)roots.size();
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& st) {
    int n = st.size(); vector<int> memo(1 << n, -1);
    function<int(int)> go = [&](int mask) {
        if (memo[mask] >= 0) return memo[mask];
        int best = 0;
        for (int i = 0; i < n; i++) if (mask >> i & 1) for (int j = 0; j < n; j++) if (j != i && (mask >> j & 1) && (st[i][0] == st[j][0] || st[i][1] == st[j][1])) { best = max(best, 1 + go(mask ^ (1 << i))); break; }
        return memo[mask] = best;
    };
    return go((1 << n) - 1);
}
int main() {
    bool ok = true;
    { vector<vector<int>> s{{0,0},{0,1},{1,0},{1,2},{2,1},{2,2}}; ok &= Solution().removeStones(s) == 5; }
    { vector<vector<int>> s{{0,0},{0,2},{1,1},{2,0},{2,2}}; ok &= Solution().removeStones(s) == 3; }
    { vector<vector<int>> s{{0,0}}; ok &= Solution().removeStones(s) == 0; }
    mt19937 rng(149);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9; set<pair<int,int>> pts; while ((int)pts.size() < n) pts.insert({(int)(rng() % 5), (int)(rng() % 5)});
        vector<vector<int>> s; for (auto &p : pts) s.push_back({p.first, p.second}); shuffle(s.begin(), s.end(), rng);
        if (Solution().removeStones(s) != brute(s)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 947" : "FAIL 947") << "\n";
}
