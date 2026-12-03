// LC 1953 Maximum Number of Weeks for Which You Can Work
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long numberOfWeeks(vector<int>& milestones) {
        long long total = 0, mx = 0;
        for (int m : milestones) { total += m; mx = max(mx, (long long)m); }
        long long rest = total - mx;           // milestones of all other projects
        // the biggest project needs a different milestone between each pair of its own
        if (mx <= rest + 1) return total;      // can interleave everything
        return 2 * rest + 1;                   // big, other, big, other, ..., big
    }
};
// ---- tests ----
map<pair<vector<int>, int>, int> memo;
int go(vector<int>& c, int last) {             // max weeks from this state
    auto key = make_pair(c, last);
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    int best = 0;
    for (int i = 0; i < (int)c.size(); i++) if (i != last && c[i] > 0) { c[i]--; best = max(best, 1 + go(c, i)); c[i]++; }
    return memo[key] = best;
}
int main() {
    bool ok = true;
    { vector<int> m{1,2,3}; ok &= Solution().numberOfWeeks(m) == 6; }
    { vector<int> m{5,2,1}; ok &= Solution().numberOfWeeks(m) == 7; }
    mt19937 rng(67);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 4; vector<int> m(n); for (auto& x : m) x = 1 + rng() % 6;
        memo.clear(); auto c = m;
        if (Solution().numberOfWeeks(m) != go(c, -1)) { ok = false; cout << "FAIL 1953 case\n"; }
    }
    cout << (ok ? "OK 1953" : "FAIL 1953") << "\n";
}
