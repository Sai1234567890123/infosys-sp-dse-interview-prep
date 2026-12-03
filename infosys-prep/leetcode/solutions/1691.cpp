// LC 1691 Maximum Height by Stacking Cuboids 
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxHeight(vector<vector<int>>& cuboids) {
        // Sort each cuboid's sides so its largest side is the height; then sort all cuboids.
        for (auto& c : cuboids) sort(c.begin(), c.end());
        sort(cuboids.begin(), cuboids.end());
        int n = cuboids.size(), best = 0;
        vector<int> dp(n);                    // dp[i] = tallest stack with cuboid i on top
        for (int i = 0; i < n; i++) {
            dp[i] = cuboids[i][2];
            for (int j = 0; j < i; j++)       // j can sit on i if all sorted sides fit
                if (cuboids[j][0] <= cuboids[i][0] && cuboids[j][1] <= cuboids[i][1] && cuboids[j][2] <= cuboids[i][2])
                    dp[i] = max(dp[i], dp[j] + cuboids[i][2]);
            best = max(best, dp[i]);
        }
        return best;
    }
};
// ---- tests ----
int bruteBest;
void bruteGo(const vector<vector<int>>& c, vector<bool>& used, int w, int l, int h, int tot) {
    bruteBest = max(bruteBest, tot);
    for (size_t i = 0; i < c.size(); i++) if (!used[i]) {
        vector<int> p = c[i]; sort(p.begin(), p.end());
        do { if (p[0] <= w && p[1] <= l && p[2] <= h) { used[i] = true; bruteGo(c, used, p[0], p[1], p[2], tot + p[2]); used[i] = false; } }
        while (next_permutation(p.begin(), p.end()));
    }
}
int main() {
    bool ok = true;
    vector<vector<int>> a = {{50,45,20},{95,37,53},{45,23,12}}, b = {{38,25,45},{76,35,3}},
        c = {{7,11,17},{7,17,11},{11,7,17},{11,17,7},{17,7,11},{17,11,7}};
    if (Solution().maxHeight(a) != 190) { ok = false; cout << "FAIL 1691 ex1\n"; }
    if (Solution().maxHeight(b) != 76) { ok = false; cout << "FAIL 1691 ex2\n"; }
    if (Solution().maxHeight(c) != 102) { ok = false; cout << "FAIL 1691 ex3\n"; }
    mt19937 rng(27);
    for (int t = 0; t < 300; t++) { // brute: build stacks from the bottom with every rotation
        int n = rng() % 4 + 1; vector<vector<int>> v(n); for (auto& x : v) x = {int(rng() % 6 + 1), int(rng() % 6 + 1), int(rng() % 6 + 1)};
        bruteBest = 0; vector<bool> used(n, false); bruteGo(v, used, 1000, 1000, 1000, 0);
        auto w = v;
        if (Solution().maxHeight(w) != bruteBest) { ok = false; cout << "FAIL 1691 brute\n"; break; }
    }
    if (ok) cout << "OK 1691\n";
}
