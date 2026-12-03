// LC 2136 Earliest Possible Day of Full Bloom
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int earliestFullBloom(vector<int>& plantTime, vector<int>& growTime) {
        int n = plantTime.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        // plant the slowest-growing seeds first; planting time is paid anyway in total
        sort(idx.begin(), idx.end(), [&](int a, int b) { return growTime[a] > growTime[b]; });
        int day = 0, ans = 0;
        for (int i : idx) {
            day += plantTime[i];                    // finished planting seed i
            ans = max(ans, day + growTime[i]);      // it blooms growTime later
        }
        return ans;
    }
};
// ---- tests ----
// brute: DP over remaining planting days of every seed, any day-by-day interleaving allowed
int brute(vector<int>& p, vector<int>& g) {
    int n = p.size(); map<vector<int>, int> memo;
    function<int(vector<int>&, int)> go = [&](vector<int>& st, int day) -> int {
        bool any = false; for (int x : st) any |= x > 0;
        if (!any) return 0;
        auto it = memo.find(st); if (it != memo.end()) return it->second;
        int best = INT_MAX;
        for (int i = 0; i < n; i++) if (st[i]) {
            st[i]--; int bloom = st[i] == 0 ? day + 1 + g[i] : 0;
            best = min(best, max(bloom, go(st, day + 1))); st[i]++; }
        return memo[st] = best;
    };
    vector<int> st = p; return go(st, 0);
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, vector<int>, int>> ex = {{{1,4,3}, {2,3,1}, 9}, {{1,2,3,2}, {2,1,2,1}, 9}, {{1}, {1}, 2}};
    for (auto& [p, g, e] : ex) { Solution s; if (s.earliestFullBloom(p, g) != e) { ok = false; cout << "FAIL 2136 example\n"; } }
    mt19937 rng(2136);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 4 + 1; vector<int> p(n), g(n);
        for (int i = 0; i < n; i++) { p[i] = rng() % 3 + 1; g[i] = rng() % 6 + 1; }
        Solution s; if (s.earliestFullBloom(p, g) != brute(p, g)) { ok = false; cout << "FAIL 2136 brute\n"; }
    }
    if (ok) cout << "OK 2136\n";
}
