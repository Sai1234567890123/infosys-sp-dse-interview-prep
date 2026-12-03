// LC 2673 Make Costs of Paths Equal in a Binary Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minIncrements(int n, vector<int>& cost) {
        int ans = 0;
        // node i (1-based) has children 2i and 2i+1; cost is 0-based, so node i is cost[i-1]
        for (int i = n / 2; i >= 1; i--) {             // bottom-up over internal nodes
            int l = cost[2 * i - 1], r = cost[2 * i];  // best path cost below each child
            ans += abs(l - r);                         // raise the cheaper sibling (only at the child itself)
            cost[i - 1] += max(l, r);                  // now both sides equal the max
        }
        return ans;
    }
};
// ---- tests ----
// brute: f(node, need) = fewest increments so every path from node down sums to exactly need
int N; vector<int> C; map<pair<int, int>, int> memo;
int f(int v, int need) {
    if (need < C[v - 1]) return 1e9;
    if (2 * v > N) return need - C[v - 1];
    auto key = make_pair(v, need);
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    int best = 1e9;
    for (int d = 0; C[v - 1] + d <= need; d++) {   // try every increment at this node
        int rest = need - C[v - 1] - d;
        best = min(best, d + f(2 * v, rest) + f(2 * v + 1, rest));
    }
    return memo[key] = best;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<int> c, int want, const char* tag) {
        int r = Solution().minIncrements(n, c);
        if (r != want) { ok = false; cout << "FAIL 2673 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk(7, {1,5,2,2,3,3,1}, 6, "ex1");
    chk(3, {5,3,3}, 0, "ex2");
    mt19937 rng(127);
    for (int it = 0; it < 300 && ok; it++) {
        int n = (it % 3 == 0) ? 3 : (it % 3 == 1 ? 7 : 15);
        vector<int> c(n); for (auto& x : c) x = 1 + rng() % 5;
        N = n; C = c; memo.clear();
        int mx = 0;   // largest root-to-leaf path
        function<void(int, int)> g = [&](int v, int s) { s += c[v - 1]; if (2 * v > n) mx = max(mx, s); else { g(2 * v, s); g(2 * v + 1, s); } };
        g(1, 0);
        int want = INT_MAX;
        for (int T = mx; T <= mx + 3; T++) want = min(want, f(1, T));
        chk(n, c, want, "brute");
    }
    cout << (ok ? "OK 2673" : "FAIL 2673") << "\n";
}
